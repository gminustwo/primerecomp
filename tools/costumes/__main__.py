"""python tools/costumes costumes --disc ... : the same as "primegen costumes ..." (command.py)"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import command

args = sys.argv[1:]
sys.exit(command.main(args[1:] if args[:1] == ['costumes'] else args))
