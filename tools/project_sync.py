#!/usr/bin/env python3
"""Project sync: keeps the "PrimeRecomp issues" project (github.com/orgs/gminustwo/projects/1) in step with this
repository's issues, through the project's Status field.

.github/workflows/project_sync.yml runs it every 30 minutes, when an issue is opened, reopened, closed, labeled or
unlabeled, and on each push to main. What it does:
- an open issue not on the project is added: "Waiting on reporter" if it has a waiting label (WAITING), else "Todo";
- an open issue on the project with no status, or at "Done" (reopened): the same;
- an open issue with a waiting label but still at "Todo": "Waiting on reporter";
- an open issue at "Waiting on reporter" whose waiting label was just taken off (an unlabeled event): "Todo";
- a closed issue not at "Done": "Done" (the project's own "Item closed" workflow does this too);
- a push to main: open issues named at the end of a pushed commit's first line, "... (#12)" or "... (#12, #34)" (how
  fixes are named here), go to "Fixed on main" - it goes out with the next release.
Any other status (set by hand: "In progress", "Fix on a branch", "Parked", ...) is left alone.

It reads only issue numbers, labels and states, and the pushed commits' first lines (matched against a pattern); no
issue text. It changes nothing but the project's items.

usage:
  project_sync.py   env PROJECT_TOKEN (read and write access to the organization's projects), GITHUB_REPOSITORY
                    (owner/name), GITHUB_EVENT_NAME and GITHUB_EVENT_PATH (the workflow's event; optional),
                    DRY_RUN=1 prints the changes without making them
Standard library only.
"""
import json
import os
import re
import sys
import urllib.error
import urllib.request

ORG, PROJECT = "gminustwo", 1
WAITING = {"waiting on user", "waiting reply"}
TODO, WAIT, MAIN, DONE = "Todo", "Waiting on reporter", "Fixed on main", "Done"
FIX_RE = re.compile(r"\((#\d+(?:\s*,\s*#\d+)*)\)\s*$")  # (a first line's end: "(#12)", "(#12, #34)")


class Api:
    def __init__(self, token):
        self.token = token

    def gql(self, query, **variables):
        req = urllib.request.Request("https://api.github.com/graphql", method="POST",
                                     data=json.dumps({"query": query, "variables": variables}).encode(),
                                     headers={"Authorization": f"Bearer {self.token}", "User-Agent": "primerecomp-project-sync"})
        with urllib.request.urlopen(req, timeout=30) as resp:
            out = json.load(resp)
        if out.get("errors"):
            raise RuntimeError("GraphQL: " + "; ".join(e.get("message", "?") for e in out["errors"]))
        return out["data"]


def load_project(api, repo):
    """(project id, Status field id, {option name: id}, {issue number: item}) - items of this repository's issues"""
    q = """query($org: String!, $num: Int!, $after: String) { organization(login: $org) { projectV2(number: $num) {
      id
      field(name: "Status") { ... on ProjectV2SingleSelectField { id options { id name } } }
      items(first: 100, after: $after) { pageInfo { hasNextPage endCursor } nodes {
        id isArchived
        fieldValueByName(name: "Status") { ... on ProjectV2ItemFieldSingleSelectValue { name } }
        content { ... on Issue { number state repository { nameWithOwner } } } } } } } }"""
    items, after = {}, None
    while True:
        p = (api.gql(q, org=ORG, num=PROJECT, after=after).get("organization") or {}).get("projectV2")
        if not p:  # (GitHub hides a private project from a token that may not see it: no error, just null)
            raise RuntimeError(f"the token can't see project {PROJECT} of {ORG}: it needs resource owner {ORG}, "
                               "Organization permissions > Projects: Read and write, and the organization's approval "
                               "if it asks for one (its settings > Personal access tokens > Pending requests)")
        for it in p["items"]["nodes"]:
            c = it.get("content") or {}
            if c.get("number") and c["repository"]["nameWithOwner"].lower() == repo.lower():
                items[c["number"]] = {"id": it["id"], "archived": it["isArchived"], "state": c["state"],
                                      "status": (it.get("fieldValueByName") or {}).get("name")}
        if not p["items"]["pageInfo"]["hasNextPage"]:
            break
        after = p["items"]["pageInfo"]["endCursor"]
    field = p["field"]
    return p["id"], field["id"], {o["name"]: o["id"] for o in field["options"]}, items


def open_issues(api, repo):
    """{number: (node id, {label names, lowercase})} of the open issues"""
    owner, name = repo.split("/", 1)
    q = """query($owner: String!, $name: String!, $after: String) { repository(owner: $owner, name: $name) {
      issues(states: OPEN, first: 100, after: $after) { pageInfo { hasNextPage endCursor } nodes {
        id number labels(first: 50) { nodes { name } } } } } }"""
    out, after = {}, None
    while True:
        iss = api.gql(q, owner=owner, name=name, after=after)["repository"]["issues"]
        for i in iss["nodes"]:
            out[i["number"]] = (i["id"], {l["name"].lower() for l in i["labels"]["nodes"]})
        if not iss["pageInfo"]["hasNextPage"]:
            return out
        after = iss["pageInfo"]["endCursor"]


def plan(issues, items, event_name, event):
    """[(number, item or None, issue node id, old status, new status, why)]"""
    want = {}  # number -> (status, why)
    for n, (_, labels) in issues.items():
        waiting = bool(labels & WAITING)
        it = items.get(n)
        if it and it["archived"]:
            continue
        if not it:
            want[n] = (WAIT if waiting else TODO, "new issue")
        elif it["status"] in (None, DONE):
            want[n] = (WAIT if waiting else TODO, "reopened" if it["status"] == DONE else "no status")
        elif waiting and it["status"] == TODO:
            want[n] = (WAIT, "waiting label")
    if event_name == "issues" and event.get("action") == "unlabeled":
        n = (event.get("issue") or {}).get("number")
        lab = ((event.get("label") or {}).get("name") or "").lower()
        it = items.get(n)
        if lab in WAITING and n in issues and not (issues[n][1] & WAITING) and it and it["status"] == WAIT:
            want[n] = (TODO, "waiting label taken off")
    if event_name == "push" and event.get("ref") == "refs/heads/main":
        for c in event.get("commits") or []:
            first = (c.get("message") or "").split("\n", 1)[0]
            m = FIX_RE.search(first)
            for n in (map(int, re.findall(r"\d+", m.group(1))) if m else []):
                it = items.get(n)
                if n in issues and not (it and it["archived"]):
                    want[n] = (MAIN, f"pushed to main in {(c.get('id') or '')[:7]}")
    for n, it in items.items():
        if it["state"] == "CLOSED" and not it["archived"] and it["status"] != DONE:
            want[n] = (DONE, "closed")
    out = []
    for n, (status, why) in sorted(want.items()):
        it = items.get(n)
        if it and it["status"] == status:
            continue
        out.append((n, it, issues[n][0] if n in issues else None, it["status"] if it else None, status, why))
    return out


def apply(api, project, field, options, changes, dry):
    lines = []
    for n, it, node, old, new, why in changes:
        lines.append(f"#{n}: {'added, ' if not it else ''}{old or '-'} -> {new} ({why})")
        print(("(dry run) " if dry else "") + lines[-1])
        if dry:
            continue
        item = it["id"] if it else api.gql("""mutation($p: ID!, $c: ID!) {
            addProjectV2ItemById(input: {projectId: $p, contentId: $c}) { item { id } } }""", p=project, c=node)[
            "addProjectV2ItemById"]["item"]["id"]
        api.gql("""mutation($p: ID!, $i: ID!, $f: ID!, $o: String!) { updateProjectV2ItemFieldValue(input: {
            projectId: $p, itemId: $i, fieldId: $f, value: {singleSelectOptionId: $o}}) { projectV2Item { id } } }""",
                p=project, i=item, f=field, o=options[new])
    return lines


def main():
    token, repo = os.environ.get("PROJECT_TOKEN", ""), os.environ.get("GITHUB_REPOSITORY", "")
    if not token:
        print("::warning::PROJECT_TOKEN isn't set: the project isn't synced (see .github/workflows/project_sync.yml)")
        return 0
    if not re.fullmatch(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+", repo):
        sys.exit("GITHUB_REPOSITORY isn't owner/name")
    event_name, event = os.environ.get("GITHUB_EVENT_NAME", ""), {}
    if os.environ.get("GITHUB_EVENT_PATH"):
        with open(os.environ["GITHUB_EVENT_PATH"], encoding="utf-8") as f:
            event = json.load(f)
    dry = os.environ.get("DRY_RUN", "") in ("1", "true")
    api = Api(token)
    project, field, options, items = load_project(api, repo)
    missing = {TODO, WAIT, MAIN, DONE} - set(options)
    if missing:
        sys.exit(f"the project's Status field has no option {', '.join(sorted(missing))}")
    issues = open_issues(api, repo)
    changes = plan(issues, items, event_name, event)
    lines = apply(api, project, field, options, changes, dry)
    print(f"{len(issues)} open issues, {len(items)} on the project, {len(changes)} change(s){' (dry run)' if dry else ''}")
    if os.environ.get("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as f:
            f.write(f"### Project sync{' (dry run)' if dry else ''}\n\n" + "".join(f"- {l}\n" for l in lines) +
                    f"\n{len(issues)} open issues, {len(items)} on the project, {len(changes)} change(s)\n")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (urllib.error.URLError, RuntimeError) as e:
        sys.exit(f"project sync failed: {e}")
