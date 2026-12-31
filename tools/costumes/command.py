"""Samus' costumes, and the original game's doors, from the player's own copies (the start screen's "Add a game").

    primegen costumes --disc <image, .nup or extracted folder> --romfs <the Remastered's romfs> --out <folder> [--only <id>,...]

Finds out which Metroid Prime games are in it and makes a folder in --out for each of their costumes:
    <id>/costume.pak.patch   the models, in the places of the game's own (the game loads it over its packages)
    <id>/picture.png         Samus in it, for the picker
    <id>/costume.txt         name, game, version, order (its place among its game's costumes)
and doors/doors.pak.patch; original/picture.png shows the game's own look. Prints "progress <0..1> <text>", "made <id>" for
each that is ready, and for a problem "error <text for the player>" (exit code 1). Without --disc it only draws the
game's own look, if that picture isn't there yet.
"""

import argparse
import importlib
import os
import shutil
import sys
import traceback

import convert
import disc
import remaster

VERSION = 1  # (a costume made by an older converter is offered to be made again: count up when the result changes)
GAMES = ('fusion', 'echoes', 'corruption', 'beyond')  # the modules with COSTUMES, matches(disc), make(id, disc, progress)


def say(*words):
    print(*words, flush=True)


def module(name):
    """None: this program doesn't have it"""
    try:
        return importlib.import_module(name)
    except ModuleNotFoundError as e:
        if e.name != name:
            raise
        return None


def write(folder, name, package, text, picture):
    """a costume's folder, there only when it is whole"""
    new = folder + '.new'
    shutil.rmtree(new, ignore_errors=True)
    os.makedirs(new)
    convert.pak(os.path.join(new, name), package)
    if picture:
        try:
            importlib.import_module('picture').draw(package, os.path.join(new, 'picture.png'))
        except Exception:  # (a costume without a picture still works)
            traceback.print_exc()
    with open(os.path.join(new, 'costume.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join('%s = %s\n' % x for x in text))
    # (the one that is there goes aside first: if a program has it open, it stays whole)
    old = folder + '.old'
    shutil.rmtree(old, ignore_errors=True)
    try:
        if os.path.isdir(folder):
            os.rename(folder, old)
        os.rename(new, folder)
    except OSError:
        traceback.print_exc()
        if os.path.isdir(old) and not os.path.isdir(folder):
            os.rename(old, folder)
        shutil.rmtree(new, ignore_errors=True)
        raise disc.DiscError("A costume couldn't be replaced because it's in use. Close the game and add it again.")
    shutil.rmtree(old, ignore_errors=True)


def own_picture(out):
    """the game's own look, for the picker"""
    p = os.path.join(out, 'original', 'picture.png')
    if not os.path.exists(p):
        os.makedirs(os.path.dirname(p), exist_ok=True)
        importlib.import_module('picture').draw(None, p + '.new')
        os.replace(p + '.new', p)


def run(a):
    if not a.disc:
        say('progress 0 Drawing Samus...')
        remaster.open_game(a.romfs)
        own_picture(a.out)
        say('progress 1 Done')
        return
    say('progress 0 Reading your game...')
    work = os.path.join(a.out, 'unpacked.new')  # (the port clears away what ends in .new)
    shutil.rmtree(work, ignore_errors=True)
    try:
        convert_disc(a, disc.open_disc(a.disc, work))
    finally:
        shutil.rmtree(work, ignore_errors=True)


def convert_disc(a, d):
    only = set(a.only.split(',')) if a.only else None
    jobs = []
    for g in GAMES:
        m = module(g)
        if m and m.matches(d):
            jobs += [(m, i, name, game) for i, name, game in m.COSTUMES]
            doors = module(m.DOORS) if hasattr(m, 'DOORS') else None
            if doors:
                jobs.append((doors, 'doors', 'Original doors', m.COSTUMES[0][2]))
    if not jobs:
        raise disc.DiscError("There's no Metroid Prime game on this disc or in this file.")
    jobs = [j for j in jobs if not only or j[1] in only]
    remaster.open_game(a.romfs)
    os.makedirs(a.out, exist_ok=True)
    failed = []
    for n, (m, i, name, game) in enumerate(jobs):

        def progress(f, what=''):
            say('progress %.4f %s' % ((n + min(max(f, 0), 1) * 0.9) / len(jobs), name + (': ' + what if what else '')))

        try:
            progress(0)
            convert.start()
            m.make(i, d, progress)
            order = [c[0] for c in m.COSTUMES].index(i) if hasattr(m, 'COSTUMES') else 0
            text = (('name', name), ('game', game), ('version', VERSION), ('order', order))
            write(
                os.path.join(a.out, i),
                'doors.pak.patch' if i == 'doors' else 'costume.pak.patch',
                convert.A,
                text,
                i != 'doors',
            )
            say('made', i)
        except disc.DiscError:
            raise
        except Exception:  # (the others may still work)
            traceback.print_exc()
            failed.append(name)
    try:
        own_picture(a.out)
    except Exception:  # (the costumes work without it)
        traceback.print_exc()
    if failed:
        raise disc.DiscError("This didn't work with this disc: " + ', '.join(failed) + '. The log has the details.')
    say('progress 1 Done')


def main(argv):
    p = argparse.ArgumentParser(prog='primegen costumes')
    p.add_argument('--disc')
    p.add_argument('--romfs', required=True)
    p.add_argument('--out', required=True)
    p.add_argument('--only')
    a = p.parse_args(argv)
    try:
        run(a)
    except disc.DiscError as e:
        say('error', e)
        return 1
    except OSError as e:
        traceback.print_exc()
        say('error', "A file couldn't be read or written: %s" % (e.strerror or e))
        return 1
    except Exception:
        traceback.print_exc()
        say('error', "This disc couldn't be used. The log has the details.")
        return 1
    return 0
