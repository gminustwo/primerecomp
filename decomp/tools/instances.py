"""Writes the units under src/rstl/instances: the functions of our finished class templates for the types the game uses them with.

  instances.py            write them again: what our headers have the types for and no other unit has yet
  instances.py --prune    after checking them: leave out what turned out different, because its types aren't right yet

What to write comes from the game's symbol names. A function whose types don't compile is left out, so run this again
when more types are done.
"""
import collections, concurrent.futures as cf, json, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import CLANG, GOOD, ROOT, Game, flags_of, unit_list

OUT = os.path.join(ROOT, 'src', 'rstl', 'instances')

# Templates and their functions' results; {C} is the class. Function templates have theirs in the symbol.
RESULTS = {
    'rstl::vector': dict.fromkeys(('push_back', 'reserve', 'resize', 'assign', 'clear', 'PutTo'), 'void')
                    | {'operator=': '{C}&', 'erase': 'typename {C}::iterator'},
    'rstl::growable_reserved_vector': dict.fromkeys(
        ('push_back', 'reserve', 'check_overflow', 'reserve_by_double_for_push_back_if_overflowed'), 'void')
                    | {'operator=': '{C}&', 'erase': 'typename {C}::iterator'},
    'rstl::reserved_vector': {},
    'rstl::key_value_vector': {'reserve': 'void'},
    'rstl::blocked_queue': {'push_back': 'void'},
    'rstl::deque': {'reserve': 'void', 'internal_erase': 'typename {C}::iterator'},
    'rstl::array': {'operator=': '{C}&', 'assign': 'void', 'PutTo': 'void'},
    'rstl::red_black_tree': {'erase': 'typename {C}::iterator', 'free_node_and_sub_nodes': 'void'},
    'rstl::optional_object': {'assign': 'void', 'clear': 'void', 'valid': 'bool'},
    'rstl::strong_ptr': {'ReleaseStrongInternal': 'void'},
    'rstl::detail::shared_ptr_base': {'ReleaseControlInternal': 'void'},
}
# Templates that only make sense whole: all their functions are virtual.
WHOLE = {'rstl::rc_ptr_private::rc_ptr_emplace_control_block', 'rstl::rc_ptr_private::rc_ptr_default_control_block',
         'rstl::rc_ptr_private::rc_ptr_allocator_control_block', 'rstl::detail::control_emplace'}
# Function templates, and the header they're in.
FUNCTIONS = {'rstl::sort': 'rstl/algorithm.hpp', 'rstl::__sort3': 'rstl/algorithm.hpp', 'rstl::__insertion_sort': 'rstl/algorithm.hpp'}
BASIC = set('void bool char short int long float double unsigned signed const volatile wchar_t char16_t char32_t operator true false'.split())
WORD = re.compile(r'(?<!::)\b[A-Za-z_]\w*(?:::~?[A-Za-z_]\w*)*')
TOKEN = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|^[ \t]*#(?:\\\n|[^\n])*|\b(namespace|class|struct|union|enum(?:\s+class)?)\s+(?:alignas\([^)]*\)\s*)?([A-Za-z_]\w*(?:::\w+)*)?\s*(<[^;{]*?>)?'
    r'\s*(?:final)?\s*(:[^;{}()]*)?([{;])|[{}]|\btypedef\b[^;{]*?(\w+)\s*;|\btemplate\b', re.S | re.M)


def definitions():
    """{name: header} of the types our headers define."""
    out = {}
    for folder, _, files in os.walk(os.path.join(ROOT, 'include')):
        for f in sorted(files):
            path = os.path.join(folder, f)
            with open(path, encoding='utf-8') as x:
                text = x.read()
            header, inside = os.path.relpath(path, os.path.join(ROOT, 'include')).replace('\\', '/'), []
            for m in TOKEN.finditer(text):
                if m[0] == '{':
                    inside.append(None)
                elif m[0] == '}':
                    del inside[-1:]
                elif m[1] or m[6]:
                    name = '::'.join([x for x in inside if x] + ([m[2] or m[6]] if m[2] or m[6] else []))
                    if m[1] and m[5] == '{':
                        inside.append(m[2])
                    if m[6] or m[1] != 'namespace' and m[2] and not m[3] and (m[5] == '{' or m[1].startswith('enum') and m[4]):
                        out.setdefault(name, header)
    return out


def cut(name):
    """(result, class, function, parameters) of a readable name; None for others."""
    depth = 0
    for end, ch in enumerate(name):
        depth += (ch == '<') - (ch == '>')
        if ch == '(' and depth == 0:
            break
    else:
        return None
    head, start, at = name[:end], 0, None
    for i, ch in enumerate(head):
        depth += (ch == '<') - (ch == '>')
        if depth == 0 and ch == ' ':
            start, at = i + 1, None
        elif depth == 0 and head.startswith('::', i):
            at = i
    return (head[:start], head[start:at], head[at + 2:], name[end:]) if at else None


def wanted():
    """{template: {the line for it: its symbols}} for what no other unit has yet."""
    g = Game.load()
    with open(os.path.join(ROOT, 'build', 'names.json'), encoding='utf-8') as f:
        names = json.load(f)
    with open(os.path.join(ROOT, 'build', 'report.json'), encoding='utf-8') as f:
        report = json.load(f)
    done = {g.addr.get(r[0]) for u, rows in report.items() if not u.replace('\\', '/').startswith('rstl/instances/')
            for r in rows if r[2] in GOOD}
    out = collections.defaultdict(lambda: collections.defaultdict(list))
    for at, symbol in g.entry.items():
        name = names.get(symbol, symbol)
        x = cut(name) if at not in done and '<' in name and '{' not in name and 'thunk' not in name else None
        if not x:
            continue
        result, cls, fn, rest = x
        kind = cls.split('<')[0]
        if f'{cls}::{fn.split("<")[0]}' in FUNCTIONS:
            out[f'{cls}::{fn.split("<")[0]}'][f'template {name};'].append(symbol)
            continue
        if cls.count('<') != cls.count('>') or not cls.endswith('>'):
            continue
        if kind in WHOLE:
            out[kind][f'template class {cls};'].append(symbol)
        elif kind in RESULTS:
            own = kind.split('::')[-1]
            if not result and fn.split('<')[0] not in (own, '~' + own):
                if fn not in RESULTS[kind]:
                    continue
                result = RESULTS[kind][fn].format(C=cls) + ' '
            elif result and '<' in fn:
                result = re.sub(r'^rstl::pointer_iterator<.*', f'typename {cls}::iterator ', result)
            out[kind][f'template {result}{cls}::{fn}{rest};'].append(symbol)
    return out


def headers(lines, defs):
    """The headers for the lines' types, and declarations for the types that have none yet."""
    need, unknown = set(), set()
    for line in lines:
        for w in WORD.findall(line):
            if w in BASIC or w in ('template', 'class', 'typename') or re.fullmatch(r'\d*[uUlL]+', w):
                continue
            while w not in defs and '::' in w and not w.startswith('rstl::'):       # a function or a value inside it
                up = w.rpartition('::')[0]
                if up in defs:
                    w = up
                    break
                unknown.add(w)
                w = up
            if w in defs:
                need.add(defs[w])
            elif not w.startswith('rstl::'):
                unknown.add(w)
    return need, unknown


def write(path, kind, lines, defs):
    need, unknown = headers(lines, defs)
    shared = kind == 'rstl::strong_ptr' or kind.startswith('rstl::detail::')
    need.add(FUNCTIONS.get(kind) or f"rstl/{'shared_ptr' if shared else 'rc_ptr' if 'rc_ptr' in kind else kind.split('::')[-1]}.hpp")
    need |= {h for w, h in (('rstl::string', 'rstl/string.hpp'), ('basic_string<', 'rstl/string.hpp'), ('auto_ptr<', 'rstl/auto_ptr.hpp'), ('single_ptr<', 'rstl/single_ptr.hpp'),
                            ('ncrc_ptr<', 'rstl/ncrc_ptr.hpp'), ('rc_ptr<', 'rstl/rc_ptr.hpp'), ('pair<', 'rstl/pair.hpp'), ('optional_object<', 'rstl/optional_object.hpp'),
                            ('tracked_allocator<', 'rstl/tracked_allocator.hpp'), ('owned_memory', 'rstl/owned_memory.hpp'), ('TFunctorR<', 'rstl/TSignal.hpp'), ('CSortedFunctor<', 'Kyoto/CSortedFunctor.hpp'), ('pair_sorter_finder<', 'rstl/functional.hpp'),
                            ('rstl::list<', 'rstl/list.hpp'), ('red_black_tree<', 'rstl/red_black_tree.hpp'), ('rstl::array<', 'rstl/array.hpp'), ('intrusive_ptr<', 'rstl/intrusive_ptr.hpp'),
                            ('shared_ptr<', 'rstl/shared_ptr.hpp'), ('CValueVersionId<', 'Kyoto/CValueVersionId.hpp'), ('TLockedToken<', 'Kyoto/CToken.hpp'),
                            ('growable_reserved_vector<', 'rstl/growable_reserved_vector.hpp'), ('reserved_vector<', 'rstl/reserved_vector.hpp'), ('rstl::vector<', 'rstl/vector.hpp'))
             if any(w in x for x in lines) and os.path.exists(os.path.join(ROOT, 'include', h))}
    plain = sorted(w for w in unknown if '::' not in w and f'{w}<' not in ' '.join(lines))
    inner = collections.defaultdict(set)
    for w in unknown:
        if '::' in w:
            inner[w.rpartition('::')[0]].add(w.rpartition('::')[2])
    text = '// Written by tools/instances.py: the game has these wherever they were first used.\n'
    text += ''.join(f'#include "{h}"\n' for h in sorted(need)) + '\n'
    alone = [w for w in plain if w not in inner]
    if unknown:
        text += '// Only their names matter here.\n' + ''.join(f'class {w};\n' for w in alone)
        for w in sorted(inner):
            if '::' not in w:
                kinds = ''.join(f'class {x}; ' for x in sorted(inner[w]))
                text += f'namespace {w} {{ {kinds}}}\n' if re.match(r'N[A-Z]|nn$|rstl_', w) else f'class {w} {{ public: {kinds}}};\n'
        text += '\n'
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text + '\n'.join(lines) + '\n')


def compiles(job):
    """Write a unit with the lines that compile; gives those."""
    path, kind, lines, defs, conf = job
    dropped = []
    for _ in range(12):
        write(path, kind, lines, defs)
        with open(path, encoding='utf-8') as f:
            at = {i + 1: x for i, x in enumerate(f.read().split('\n'))}
        p = subprocess.run([CLANG, *flags_of(conf), '-fsyntax-only', '-Wno-everything', '-Werror=delete-incomplete', '-ferror-limit=0', '-fno-caret-diagnostics', '-ftemplate-backtrace-limit=0', path],
                           capture_output=True, text=True, encoding='utf-8', errors='replace')
        if p.returncode == 0:
            return path, lines, dropped, ''
        bad = {at.get(int(n), '') for f, n in re.findall(r'^(.*?):(\d+):\d+: ', p.stderr, re.M) if os.path.basename(f) == os.path.basename(path)}
        bad &= set(lines)
        for x in re.split(r'^(?=.*?: (?:fatal )?error: )', p.stderr, flags=re.M)[1:]:      # most errors only come at the file's end: go by the type they name
            if any(os.path.basename(f) == os.path.basename(path) and at.get(int(n), '') in bad for f, n in re.findall(r'^(.*?):(\d+):\d+: ', x, re.M)):
                continue
            m = re.search(r"error: .*incomplete type '(?:const )?([^']+)'", x) or re.search(r"error: deleting pointer to incomplete type '([^']+)'", x)
            named = [m[1]] if m else re.findall(r"instantiation of [^']*'([^']+)' requested here", x)[-1:] or re.findall(r"'([^']+)'", x)[:1]
            words = {w for t in named for w in WORD.findall(t if m else t.partition('<')[2]) if not w.startswith(('rstl::', 'IAllocator')) and w not in BASIC}
            fn = '' if m else (re.search(r'>::(~?\w+)(?:<.*)?$', named[0]) or ['', ''])[1] if named else ''
            bad |= {y for y in lines if words and words <= set(WORD.findall(y)) and (not fn or re.search(rf'>::{fn}[(<]', y))}
        if not bad:
            return path, [], lines, p.stderr[:600]
        dropped += sorted(bad)
        lines = [x for x in lines if x not in bad]
        if not lines:
            break
    if os.path.exists(path):
        os.remove(path)
    return path, [], dropped, ''


def prune(have, defs):
    """Write the units again without the lines whose functions came out different in the last check."""
    symbols = {line: (kind, some) for kind, lines in have.items() for line, some in lines.items()}
    for f in sorted(os.listdir(OUT)):
        with open(os.path.join(OUT, f), encoding='utf-8') as x:
            lines = [y for y in x.read().split('\n') if y in symbols]
        with open(os.path.join(ROOT, 'build', 'grades', 'rstl', 'instances', f[:-4] + '.json'), encoding='utf-8') as x:
            bad = {r[0] for r in json.load(x)['rows'] if r[2].startswith('WRONG')}
        keep = [y for y in lines if not bad & set(symbols[y][1])]
        for y in set(lines) - set(keep):
            print(f'{f}: {y}')
        if not keep:
            os.remove(os.path.join(OUT, f))
        elif len(keep) < len(lines):
            write(os.path.join(OUT, f), symbols[keep[0]][0], keep, defs)


def main():
    defs = definitions()
    jobs, conf = [], next(iter(unit_list('rstl/vector_instances').values()))
    if '--prune' in sys.argv:
        prune(wanted(), defs)
        return
    for kind, lines in sorted(wanted().items()):
        lines = sorted(lines)
        groups = collections.defaultdict(list)
        for x in lines:                 # by the folder of its first type's header, so a unit stays small
            need = sorted(headers([x], defs)[0])
            groups[need[0].split('/')[0] if need and len(lines) > 60 else ''].append(x)
        for folder, some in groups.items():
            name = kind.split('::')[-1] + (f'_{folder}' if folder else '')
            jobs += [(os.path.join(OUT, f'{name}{i // 150 + 1 if len(some) > 150 else ""}.cpp'), kind, some[i:i + 150], defs, conf) for i in range(0, len(some), 150)]
    keep = set()
    with cf.ThreadPoolExecutor(8) as ex:
        for path, lines, dropped, err in ex.map(compiles, jobs):
            print(f'{len(lines):5} written, {len(dropped):4} left out  {os.path.basename(path)}  {err}')
            if '--list' in sys.argv:
                print(*('        ' + x[:200] for x in dropped), sep='\n')
            if lines:
                keep.add(os.path.basename(path))
    if os.path.isdir(OUT):
        for f in os.listdir(OUT):
            if f.endswith('.cpp') and f not in keep:
                os.remove(os.path.join(OUT, f))


if __name__ == '__main__':
    main()
