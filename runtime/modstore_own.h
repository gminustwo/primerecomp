// Made by tools/mods/make_mods.py from tools/mods/*/mod.ini: the project's own mods, as they come with the program
#pragma once
static const char *const OWN_MODS[] = {
    // Charge at Once
    "[mod]\n"
    "id = charge-at-once\n"
    "name = Charge at Once\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = gameplay\n"
    "about = Hold fire and the beam charges right away, as on the GameCube\n"
    "feature = charge_at_once\n"
    "text = With the Charge Beam, holding fire charges a shot right away, as in the GameCube game. The remaster fires a short burst first.\n"
    "text = Tapping fire works as always.\n",
    // Flick Stick
    "[mod]\n"
    "id = flick-stick\n"
    "name = Flick Stick\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = controls\n"
    "about = Point the right stick, and Samus turns to face that way\n"
    "feature = flick_stick\n"
    "not_with = legacy-sticks\n"
    "text = Push the right stick all the way out and Samus turns to face that way at once: up is ahead, right a quarter turn right, down behind you. Keep it out and turn it around, and she turns with it. Let it back in to stop.\n"
    "text = The right stick no longer looks up and down. Use the gyro for that (Gyro aiming on the Input tab, with the game's Hybrid or Pointer controls) or the mouse. In the Morph Ball and while locked on, the stick works as in the game.\n",
    // Instant Scanning
    "[mod]\n"
    "id = instant-scanning\n"
    "name = Instant Scanning\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = gameplay\n"
    "about = A scan is done as it starts, with its text and pictures at once\n"
    "feature = instant_scan\n"
    "text = Lock on with the Scan Visor and press scan: it's done right away. The text is there in full instead of being typed out, and the pictures at the sides are there with it.\n"
    "text = The notice that something was added to your Log Book is skipped. It's added all the same.\n",
    // Legacy Sticks
    "[mod]\n"
    "id = legacy-sticks\n"
    "name = Legacy Sticks\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = controls\n"
    "about = Walk and turn with the left stick, look up and strafe with the right\n"
    "feature = legacy_sticks\n"
    "not_with = flick-stick\n"
    "text = The left stick walks forward and back and turns Samus. The right stick looks up and down and strafes, as in the Legacy layout of many shooters.\n"
    "text = For the game's Dual Stick controls (pause, Options, Controls, Control Scheme). In the Morph Ball and while locked on, the left stick works as in the game.\n",
    // Original Doors
    "[mod]\n"
    "id = original-doors\n"
    "name = Original Doors\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = look\n"
    "about = The GameCube game's doors, made from your own disc\n"
    "feature = original_doors\n"
    "text = The blast doors as they were in Metroid Prime on the GameCube, in place of the remaster's.\n"
    "text = Nothing of the game is in this download. The doors are made on your computer from your own copy of Metroid Prime (GameCube) or the Metroid Prime Trilogy (Wii), which is read once. Without one, they can't be made.\n",
    // Scan Dash
    "[mod]\n"
    "id = scan-dash\n"
    "name = Scan Dash\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = gameplay\n"
    "about = Dash sideways off a scan target, as in the first GameCube version\n"
    "feature = scan_dash\n"
    "text = Lock on to something with the Scan Visor, hold left or right and jump: Samus dashes sideways. Let go of the lock-on during the dash to fly on.\n"
    "text = The GameCube game's first version allowed this. Later versions and the remaster don't.\n",
    // Swap Map Sticks
    "[mod]\n"
    "id = swap-map-sticks\n"
    "name = Swap Map Sticks\n"
    "author = rengar\n"
    "version = 1.0\n"
    "kind = controls\n"
    "about = On the map, the left stick moves it and the right stick turns it\n"
    "feature = swap_map_sticks\n"
    "text = On the map screen the left stick moves the map around and the right stick turns it, as the sticks move and look in play. The game has them the other way around.\n"
    "text = The map's own prompts still show the game's sticks.\n",
};
