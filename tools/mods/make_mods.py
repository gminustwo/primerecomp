#!/usr/bin/env python3
"""The project's own mods (a folder each here, with its mod.ini: runtime/modstore.c):

  make_mods.py                 writes runtime/modstore_own.h, the copies that come with the program
  make_mods.py --site FOLDER   also writes them into a checkout of github.com/gminustwo/mods, game folder FOLDER (e.g.
                               ../mods/reprimed): mod.json, the .zip and a picture of each (needs Pillow)

The pictures (1.png) are drawn here: nothing of the game is in them. A mod that has a picture from the game there
(1.jpg) keeps it as its first one, with the drawn one after it (2.png) if that shows what's different. Nothing in them names the mod: its card does that under the picture."""
import argparse, io, json, math, os, zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DATE = '2026-12-31'
DATES = {'instant-scanning': '2027-01-01'}
AI = 'Made with Claude.'


def mods():
    for name in sorted(os.listdir(HERE)):
        path = os.path.join(HERE, name, 'mod.ini')
        if not os.path.isfile(path):
            continue
        text = open(path, encoding='utf-8').read().replace('\r\n', '\n')
        m = {'text': []}
        for line in text.split('\n')[1:]:
            if '=' not in line:
                continue
            k, v = (x.strip() for x in line.split('=', 1))
            m['text'].append(v) if k == 'text' else m.__setitem__(k, v)
        assert text.startswith('[mod]\n') and m['id'] == name and len(m['about']) <= 70, name
        yield m, text


def header():
    out = ['// Made by tools/mods/make_mods.py from tools/mods/*/mod.ini: the project\'s own mods, as they come with the program',
           '#pragma once', 'static const char *const OWN_MODS[] = {']
    for m, text in mods():
        out.append(f'    // {m["name"]}')
        for line in text.rstrip('\n').split('\n'):
            out.append('    "%s\\n"' % line.replace('\\', '\\\\').replace('"', '\\"'))
        out[-1] += ','
    out.append('};')
    path = os.path.join(ROOT, 'runtime', 'modstore_own.h')
    new = '\n'.join(out) + '\n'
    if not os.path.exists(path) or open(path, encoding='utf-8').read() != new:
        open(path, 'w', encoding='utf-8', newline='\n').write(new)
    print('runtime/modstore_own.h')


# ---------------------------------------------------------------- the pictures (drawn at twice their size)
K = 2
W, H = 1280 * K, 720 * K
LINE, BRIGHT, DIM, INK = (255, 132, 38), (255, 206, 112), (122, 66, 26), (14, 11, 12)


class Canvas:
    def __init__(self, font):
        from PIL import Image, ImageDraw, ImageFilter
        self.Image, self.Draw, self.Filter, self.font = Image, ImageDraw, ImageFilter, font
        y = Image.linear_gradient('L').resize((W, H))
        self.im = Image.composite(Image.new('RGB', (W, H), (52, 22, 8)), Image.new('RGB', (W, H), (10, 9, 12)), y.point(lambda v: v * 9 // 10))
        self.d = ImageDraw.Draw(self.im)
        for gy in range(0, H, 40 * K):
            for gx in range(0, W, 40 * K):
                self.d.ellipse((gx - 2, gy - 2, gx + 2, gy + 2), fill=(66, 34, 18))

    def glow(self, draw, color, blur=16):
        """What draw(d, color) draws, with light around it."""
        a = self.Image.new('L', (W, H))
        draw(self.Draw.Draw(a), 255)
        self.im.paste(self.Image.new('RGB', (W, H), color), mask=a.filter(self.Filter.GaussianBlur(blur * K)).point(lambda v: v * 6 // 10))
        self.im.paste(self.Image.new('RGB', (W, H), color), mask=a)
        self.d = self.Draw.Draw(self.im)

    def text(self, x, y, t, size, color=BRIGHT, anchor='mm'):
        from PIL import ImageFont
        self.d.text((x * K, y * K), t, font=ImageFont.truetype(self.font, size * K), fill=color, anchor=anchor)

    def stick(self, x, y, r, dx=0.0, dy=0.0, lit=True):
        """A stick seen from above, pushed by dx, dy (-1 to 1)"""
        x, y, r = x * K, y * K, r * K
        c = LINE if lit else DIM
        self.d.ellipse((x - r, y - r, x + r, y + r), fill=(24, 15, 12), outline=c, width=5 * K)
        px, py, q = x + dx * r * 0.52, y + dy * r * 0.52, r * 0.56
        self.d.ellipse((px - q, py - q, px + q, py + q), fill=(92, 42, 14) if lit else (40, 26, 20), outline=BRIGHT if lit else DIM, width=5 * K)
        self.d.ellipse((px - q * .62, py - q * .62, px + q * .62, py + q * .62), outline=c, width=3 * K)

    def arrow(self, x0, y0, x1, y1, color=BRIGHT, width=12, head=34):
        a = math.atan2(y1 - y0, x1 - x0)
        bx, by = x1 - math.cos(a) * head * 0.8, y1 - math.sin(a) * head * 0.8

        def draw(d, c):
            d.line((x0 * K, y0 * K, bx * K, by * K), fill=c, width=width * K)
            d.polygon([(x1 * K, y1 * K)] + [((x1 - math.cos(a + s) * head) * K, (y1 - math.sin(a + s) * head) * K) for s in (0.52, -0.52)], fill=c)
        self.glow(draw, color, 8)

    def sweep(self, x, y, r, a0, a1, color=BRIGHT, width=12, head=34):
        """An arrow along a circle from a0 to a1 (degrees, clockwise, 0 to the right)"""
        cut = math.degrees(head * 0.8 / r) * (1 if a1 > a0 else -1)
        e, t = math.radians(a1 - cut), (1 if a1 > a0 else -1)
        tip = (x + math.cos(math.radians(a1)) * r, y + math.sin(math.radians(a1)) * r)

        def draw(d, c):
            d.arc(((x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K), min(a0, a1 - cut), max(a0, a1 - cut), fill=c, width=width * K)
            d.polygon([(tip[0] * K, tip[1] * K)] + [((x + math.cos(e) * (r - width / 2 + s)) * K, (y + math.sin(e) * (r - width / 2 + s)) * K) for s in (-head * .55, head * .55)], fill=c)
        self.glow(draw, color, 8)

    def view(self, x, y, angle, r=150, color=LINE):
        """Someone seen from above, and the way they look (degrees, 0 to the right)"""
        a = self.Image.new('L', (W, H))
        self.Draw.Draw(a).pieslice(((x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K), angle - 32, angle + 32, fill=90)
        self.im.paste(self.Image.new('RGB', (W, H), color), mask=a)
        self.d = self.Draw.Draw(self.im)
        q = 26
        self.d.ellipse(((x - q) * K, (y - q) * K, (x + q) * K, (y + q) * K), fill=(60, 28, 12), outline=color, width=5 * K)

    def done(self):
        return self.im.resize((1280, 720), self.Image.LANCZOS)


def flick_stick(c):
    c.stick(360, 320, 150, 0.9, 0)
    c.text(360, 570, 'Right stick to the right', 28, LINE)
    c.view(900, 340, -90, color=DIM)
    c.view(900, 340, 0)
    c.sweep(900, 340, 190, -90, -6)
    c.text(900, 570, 'Samus faces right at once', 28, LINE)


def legacy_sticks(c):
    for x, a, b in ((350, 'Walk', 'Turn'), (930, 'Look', 'Strafe')):
        c.stick(x, 320, 110)
        c.arrow(x, 190, x, 120); c.arrow(x, 450, x, 520)
        c.text(x + 30, 130, a, 30, LINE, 'lm')
        if b == 'Turn':
            c.sweep(x, 320, 170, -38, 38); c.sweep(x, 320, 170, 218, 142)
        else:
            c.arrow(x + 130, 320, x + 205, 320); c.arrow(x - 130, 320, x - 205, 320)
        c.text(x + 222, 320, b, 30, LINE, 'lm')
    c.text(350, 570, 'Left stick', 28, LINE); c.text(930, 570, 'Right stick', 28, LINE)


def swap_map_sticks(c):
    for x, t in ((350, 'Left stick moves the map'), (930, 'Right stick turns it')):
        c.stick(x, 410, 85)
        c.text(x, 545, t, 28, LINE)
        rooms = [(-120, -55, 0, 20), (0, -25, 70, 45), (70, -75, 150, 5), (-60, 20, 0, 75)]
        ang = 0 if x < 600 else 0.35
        for r in rooms:
            pts = [(r[0], r[1]), (r[2], r[1]), (r[2], r[3]), (r[0], r[3])]
            pts = [((x + p * math.cos(ang) - q * math.sin(ang)) * K, (185 + p * math.sin(ang) + q * math.cos(ang)) * K) for p, q in pts]
            c.d.polygon(pts, fill=(58, 27, 11), outline=LINE, width=4 * K)
    c.arrow(165, 185, 95, 185); c.arrow(535, 185, 605, 185)
    c.sweep(930, 185, 190, -40, 30); c.sweep(930, 185, 190, 140, 210)


def scan_dash(c):
    c.view(640, 440, -90, 300, DIM)
    for r, w in ((62, 5), (40, 4)):
        c.glow(lambda d, f: d.ellipse(((640 - r) * K, (130 - r) * K, (640 + r) * K, (130 + r) * K), outline=f, width=w * K), BRIGHT, 8)
    for s in (-1, 1):
        c.d.line(((640 + s * 62) * K, 130 * K, (640 + s * 92) * K, 130 * K), fill=BRIGHT, width=5 * K)
    c.text(770, 130, 'Scan target', 28, LINE, 'lm')
    for i, x in enumerate((760, 850, 930)):
        q = 24 - i * 2
        c.d.ellipse(((x - q) * K, (440 - q) * K, (x + q) * K, (440 + q) * K), outline=tuple(v * (3 - i) // 4 for v in LINE), width=4 * K)
    c.arrow(985, 440, 1130, 440, width=16, head=46)
    c.text(640, 560, 'Hold right, jump', 28, LINE)


def charge_at_once(c):
    for y, t, lit in ((210, 'The remaster', False), (430, 'With this mod', True)):
        c.text(120, y, t, 30, BRIGHT if lit else LINE, 'lm')
        x = 430
        if not lit:
            for i in range(3):
                c.d.ellipse(((x + i * 62) * K, (y - 13) * K, (x + i * 62 + 26) * K, (y + 13) * K), fill=LINE)
            x += 210
        for i in range(7):
            r = 10 + i * (7 if lit else 6.2)
            cx = x + 25 + i * (88 if lit else 72)
            f = BRIGHT if lit else LINE
            if i == 6:
                c.glow(lambda d, v, r=r, cx=cx: d.ellipse(((cx - r) * K, (y - r) * K, (cx + r) * K, (y + r) * K), fill=v), f, 22 if lit else 10)
            else:
                c.d.ellipse(((cx - r) * K, (y - r) * K, (cx + r) * K, (y + r) * K), outline=f, width=5 * K)
    c.text(640, 560, 'Holding fire', 28, LINE)


def original_doors(c):
    def six(x, y, r, turn=0.0):
        return [((x + math.cos(math.radians(60 * i) + turn) * r) * K, (y + math.sin(math.radians(60 * i) + turn) * r) * K) for i in range(6)]
    x, y = 640, 320
    c.d.polygon(six(x, y, 285), fill=(30, 19, 15), outline=DIM, width=8 * K)
    c.d.polygon(six(x, y, 245), fill=(44, 26, 18), outline=LINE, width=6 * K)
    c.glow(lambda d, f: d.polygon(six(x, y, 185), fill=f), (44, 132, 196), 30)
    c.d.polygon(six(x, y, 185), fill=(30, 88, 140), outline=(150, 220, 255), width=6 * K)
    for r in (140, 95, 50):
        c.d.polygon(six(x, y, r), outline=(104, 184, 232), width=4 * K)
    for i in range(6):
        p, q = six(x, y, 50)[i], six(x, y, 185)[i]
        c.d.line((*p, *q), fill=(104, 184, 232), width=4 * K)


def instant_scanning(c):
    def panel(x, text, bar, lit):
        col = BRIGHT if lit else LINE
        c.d.rounded_rectangle(((x - 250) * K, 150 * K, (x + 250) * K, 480 * K), 18 * K, fill=(26, 16, 12), outline=col, width=5 * K)
        for i, w in enumerate((400, 430, 380, 420, 250)):  # the text: lines, as far as they're there
            n = max(0.0, min(1.0, text * 5 - i))
            c.d.rounded_rectangle(((x - 215) * K, (190 + i * 42) * K, (x - 215 + w) * K, (206 + i * 42) * K), 8 * K, fill=(48, 28, 18))
            if n:
                c.d.rounded_rectangle(((x - 215) * K, (190 + i * 42) * K, (x - 215 + w * n) * K, (206 + i * 42) * K), 8 * K, fill=col)
        c.d.rounded_rectangle(((x - 215) * K, 425 * K, (x + 215) * K, 449 * K), 12 * K, outline=col, width=4 * K)
        draw = lambda d, f: d.rounded_rectangle(((x - 207) * K, 433 * K, (x - 207 + 414 * bar) * K, 441 * K), 4 * K, fill=f)
        c.glow(draw, col, 10) if lit else draw(c.d, col)
    panel(340, 0.34, 0.45, False)
    panel(940, 1, 1, True)
    c.text(340, 560, 'The game', 28, LINE)
    c.text(940, 560, 'With this mod', 28, LINE)


PICTURES = {'instant-scanning': instant_scanning, 'flick-stick': flick_stick, 'legacy-sticks': legacy_sticks, 'swap-map-sticks': swap_map_sticks, 'scan-dash': scan_dash,
            'charge-at-once': charge_at_once, 'original-doors': original_doors}


DRAWN_TOO = 'instant-scanning', 'charge-at-once'  # (the game and the mod side by side)


def site(folder):
    font = os.path.join(os.path.dirname(os.path.abspath(folder)), 'site', 'fonts', 'Inter-SemiBold.ttf')
    for m, text in mods():
        to = os.path.join(folder, m['id'])
        os.makedirs(to, exist_ok=True)
        z = io.BytesIO()
        with zipfile.ZipFile(z, 'w', zipfile.ZIP_DEFLATED) as f:
            f.writestr(zipfile.ZipInfo('mod.ini', (2026, 12, 31, 0, 0, 0)), text, zipfile.ZIP_DEFLATED)
        open(os.path.join(to, m['id'] + '.zip'), 'wb').write(z.getvalue())
        real = os.path.exists(os.path.join(to, '1.jpg'))
        drawn = '1.png' if not real else '2.png' if m['id'] in DRAWN_TOO else None
        j = {'name': m['name'], 'author': m['author'], 'kind': m['kind'], 'version': m['version'], 'date': DATES.get(m['id'], DATE), 'about': m['about'],
             'description': m['text'], 'file': m['id'] + '.zip', 'pictures': ['1.jpg'] * real + [drawn] * bool(drawn), 'ai': AI}
        open(os.path.join(to, 'mod.json'), 'w', encoding='utf-8', newline='\n').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')
        if drawn:
            c = Canvas(font)
            PICTURES[m['id']](c)
            c.done().save(os.path.join(to, drawn), optimize=True)
        if real and os.path.exists(os.path.join(to, '1.png')):
            os.remove(os.path.join(to, '1.png'))
        print(to)


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--site')
    a = p.parse_args()
    header()
    if a.site:
        site(a.site)
