"""Render the local decompilation progress dashboard from current worklist grades."""
from __future__ import annotations

import json
import math
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from check import GOOD, Game  # noqa: E402


WIDTH, HEIGHT = 2048.0, 960.0
REPORT = ROOT / 'build' / 'report.json'
GRADES = ROOT / 'build' / 'grades'
OVERRIDES = ROOT / 'decomp-tracker-overrides.json'
OUTPUT = ROOT / 'decomp-tracker.html'


def worst(row: list[float], side: float) -> float:
    total = sum(row)
    if not row or total <= 0:
        return math.inf
    return max(side * side * max(row) / (total * total), total * total / (side * side * min(row)))


def squarify(items: list[dict], width: float, height: float) -> list[tuple[dict, float, float, float, float]]:
    total = sum(item['size'] for item in items) or 1
    remaining = [dict(item, area=item['size'] * width * height / total) for item in items]
    remaining.sort(key=lambda item: item['area'], reverse=True)
    x = y = 0.0
    row: list[dict] = []
    placed = []

    def place(current: list[dict], left: float, top: float, w: float, h: float) -> tuple[float, float, float, float]:
        area = sum(item['area'] for item in current)
        if w >= h:
            strip_h = area / w if w else 0
            cursor = left
            for item in current:
                cell_w = item['area'] / strip_h if strip_h else 0
                placed.append((item, cursor, top, cell_w, strip_h))
                cursor += cell_w
            return left, top + strip_h, w, max(0.0, h - strip_h)
        strip_w = area / h if h else 0
        cursor = top
        for item in current:
            cell_h = item['area'] / strip_w if strip_w else 0
            placed.append((item, left, cursor, strip_w, cell_h))
            cursor += cell_h
        return left + strip_w, top, max(0.0, w - strip_w), h

    while remaining:
        next_item = remaining[0]
        side = min(width, height)
        candidate = [item['area'] for item in row] + [next_item['area']]
        if not row or worst(candidate, side) <= worst([item['area'] for item in row], side):
            row.append(remaining.pop(0))
        else:
            x, y, width, height = place(row, x, y, width, height)
            row = []
    if row:
        place(row, x, y, width, height)
    return placed


def grade_code(grade: str, detail: str) -> int:
    if grade in ('exact', 'exact data'):
        return 0
    if grade in ('equivalent', 'mocked'):
        return 1
    if grade in ('partial', 'WRONG', 'WRONG DATA'):
        match = re.search(r'(\d+)% reached', detail)
        progress = min(100, max(0, int(match.group(1)))) if match else 35
        return 2 + min(7, progress * 8 // 101)
    return 10


def main() -> None:
    if not REPORT.exists():
        raise SystemExit('build/report.json is missing; run tools/check.py first')

    game = Game.load()
    grades: dict[int, tuple[str, str, float]] = {}
    report = json.loads(REPORT.read_text(encoding='utf-8'))
    for rows in report.values():
        for name, _, grade, detail in rows:
            if name in game.addr:
                grades[game.addr[name]] = (grade, detail, REPORT.stat().st_mtime)

    # Use newer per-unit targeted checks over the last full report.
    report_time = REPORT.stat().st_mtime
    for path in GRADES.rglob('*.json'):
        try:
            data = json.loads(path.read_text(encoding='utf-8'))
        except (OSError, json.JSONDecodeError):
            continue
        started = float(data.get('started', 0))
        for row in data.get('rows', []):
            if len(row) < 3 or row[0] not in game.addr:
                continue
            address = game.addr[row[0]]
            previous = grades.get(address)
            if started > report_time or previous is None:
                grades[address] = (row[2], row[3] if len(row) > 3 else '', started)

    overrides = json.loads(OVERRIDES.read_text(encoding='utf-8')) if OVERRIDES.exists() else {}
    for symbol, (grade, detail) in overrides.items():
        if symbol in game.addr:
            grades[game.addr[symbol]] = (grade, detail, math.inf)
        else:
            raise SystemExit(f'tracker override is not a game function: {symbol}')

    names = json.loads((ROOT / 'build' / 'names.json').read_text(encoding='utf-8'))
    items = []
    total_bytes = done_bytes = done_functions = exact_bytes = 0
    for address, symbol in game.entry.items():
        size = int(game.size[symbol])
        grade, detail, _ = grades.get(address, ('untested', '', 0))
        total_bytes += size
        if grade in GOOD:
            done_bytes += size
            done_functions += 1
        if grade in ('exact', 'exact data'):
            exact_bytes += size
        demangled = names.get(symbol, symbol)
        items.append({'name': demangled, 'size': max(1, size), 'grade': grade, 'detail': detail})

    percent = 100 * done_bytes / total_bytes if total_bytes else 0
    shown_percent = math.floor(percent * 100) / 100
    exact_percent = 100 * exact_bytes / total_bytes if total_bytes else 0
    rects = squarify(items, WIDTH, HEIGHT)
    tiles = []
    labels = []
    for item, x, y, w, h in rects:
        grade = item['grade']
        desc = item['detail']
        label = item['name']
        tiles.append([round(x), round(y), max(1, round(w)), max(1, round(h)), grade_code(grade, desc)])
        if w >= 96 and h >= 28:
            max_chars = max(6, min(22, int((w - 8) / 8)))
            short = label if len(label) <= max_chars else label[:max_chars - 1] + '…'
            labels.append([round(x + 7), round(y + min(h - 7, 22)), short])

    html_doc = f'''<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Metroid Prime Remastered decompilation progress</title>
<style>
:root {{ color-scheme: dark; font-family: Inter, "Segoe UI", Arial, sans-serif; background: #121009; color: #f4efdf; }}
* {{ box-sizing: border-box; }}
body {{ margin: 0; background: #121009; }}
.page {{ padding: 28px 2.15vw 22px; }}
.top {{ display: flex; align-items: center; justify-content: space-between; gap: 28px; }}
h1 {{ margin: 0; font-size: clamp(30px, 2.25vw, 48px); line-height: 1.14; letter-spacing: -.035em; font-weight: 800; }}
.metrics {{ margin: 12px 0 27px; color: #c9b78d; font-size: clamp(17px, 1.5vw, 27px); line-height: 1.48; max-width: 1320px; }}
.open {{ flex: 0 0 auto; color: #f4efdf; border: 2px solid #393323; border-radius: 13px; padding: 17px 25px; font-size: clamp(16px, 1.4vw, 24px); font-weight: 700; }}
.open:hover {{ background: #201d14; }}
.legend {{ display: flex; flex-wrap: wrap; align-items: center; gap: 10px 32px; margin: 0 0 20px; color: #f2eee2; font-size: clamp(15px, 1.22vw, 22px); }}
.item {{ display: inline-flex; align-items: center; gap: 12px; }}
.swatch {{ width: 21px; height: 21px; border-radius: 5px; display: inline-block; }}
.exact {{ background: #13823e; }} .tested {{ background: #819f18; }}
.partial {{ background: linear-gradient(90deg, #304066, #3b6fe2); }} .idle {{ background: #49453d; }}
.map {{ width: 100%; height: calc(100vh - 225px); min-height: 510px; overflow: hidden; }}
canvas {{ width: 100%; height: 100%; display: block; image-rendering: pixelated; }}
.foot {{ margin-top: 9px; color: #887f6b; font-size: 13px; }}
@media (max-width: 760px) {{ .page {{ padding: 22px 18px; }} .top {{ align-items: flex-start; flex-direction: column; gap: 14px; }} .metrics {{ margin-bottom: 20px; }} .map {{ height: 70vh; min-height: 500px; }} .legend {{ gap: 9px 18px; }} }}
</style>
</head>
<body>
<main class="page">
  <header class="top">
    <div>
      <h1>Metroid Prime Remastered is {shown_percent:.2f}% decompiled</h1>
      <p class="metrics">{done_functions:,} of {len(game.entry):,} functions, {done_bytes / 1e6:.2f} MB of {total_bytes / 1e6:.2f} MB of code. {exact_percent:.2f}% of the code is the same machine code as the original.</p>
    </div>
    <a class="open" href="https://port-tracker.gminustwo.workers.dev/#decomp-mpr-decomp" target="_blank" rel="noreferrer">Open the project</a>
  </header>
  <div class="legend" aria-label="Progress legend">
    <span class="item"><i class="swatch exact"></i>Done, same machine code</span>
    <span class="item"><i class="swatch tested"></i>Done, same behavior in tests</span>
    <span class="item"><i class="swatch partial"></i>Partly done, brighter is further</span>
<span class="item"><i class="swatch idle"></i>Not started</span>
  </div>
  <section class="map" aria-label="Treemap of decompilation functions by code size and checker status">
    <canvas id="decomp-map" width="{int(WIDTH)}" height="{int(HEIGHT)}" aria-label="Each rectangle represents a function, sized by code bytes and colored by checker status."></canvas>
  </section>
  <p class="foot">Updated from the current checker report and newer unit grade files.</p>
</main>
<script>
const tiles = {json.dumps(tiles, separators=(',', ':'))};
const labels = {json.dumps(labels, ensure_ascii=True, separators=(',', ':'))};
const colors = ['#13823e','#819f18','#304066','#314875','#334d83','#35558f','#365d9e','#3866af','#3a6fc6','#3b6fe2','#49453d'];
const canvas = document.getElementById('decomp-map');
const ctx = canvas.getContext('2d');
ctx.fillStyle = '#121009';
ctx.fillRect(0, 0, canvas.width, canvas.height);
for (const [x, y, w, h, color] of tiles) {{
  ctx.fillStyle = colors[color];
  ctx.fillRect(x + 1, y + 1, Math.max(0, w - 2), Math.max(0, h - 2));
}}
ctx.fillStyle = '#f7f1df';
ctx.font = '600 16px Segoe UI, Arial, sans-serif';
for (const [x, y, text] of labels) ctx.fillText(text, x, y);
</script>
</body>
</html>
'''
    OUTPUT.write_text(html_doc, encoding='utf-8')
    print(f'{OUTPUT}: {shown_percent:.2f}% ({done_functions:,}/{len(game.entry):,} functions), {len(rects):,} tiles, {len(overrides)} verified overrides')


if __name__ == '__main__':
    main()
