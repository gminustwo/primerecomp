# Coming next release

Reported issues still being worked on. Each says what we know so far and what would help, so if you have the log or the
save we're asking for, please add it to the issue.

### The Phazon Beam does nothing to some enemies ([#216](https://github.com/gminustwo/reprimed/issues/216))

With the **Phazon Beam anywhere** cheat, Metroids, Sheegoths, Thardus and the first Chozo Ghost take no damage. In the
game itself the beam only appears in the Impact Crater, so enemies elsewhere may have no damage value for it. Nothing to
send for this one.

### Frame rate drops with lightning on screen ([#215](https://github.com/gminustwo/reprimed/issues/215))

Reported with the Wave Beam and in the Power Bomb chamber, on a card whose video memory was nearly full. The whole
`reprimed.log` of a run that goes there helps, and whether it still happens in v1.0.1.

### Blurry patches with FSR 4 ([#221](https://github.com/gminustwo/reprimed/issues/221))

Reported on a Radeon RX 9070 XT. v1.0.1 sharpens the picture only once and keeps the HUD's mask off the world, which
helps FSR 3. FSR 4 needs a Radeon RX 9000 card, so it's untested here: it would help to know how it looks in v1.0.1, with
the log of that run.

### Music stops after loading a save ([#210](https://github.com/gminustwo/reprimed/issues/210))

It happened once, and came back in another area. Since v0.2.4 the log says which music starts, stops or runs out of
data. If it happens to you, please attach the `reprimed.log` of that run.

### Stutter when a new room loads ([#160](https://github.com/gminustwo/reprimed/issues/160))

v0.2.4 made the stalls shorter on the Steam Deck. Larger rooms can still take 0.1 to 0.3 seconds.

### No scan icon on the elevator in Biohazard Containment ([#158](https://github.com/gminustwo/reprimed/issues/158))

Seen on a Radeon 890M with OpenGL. It would help to know whether the icon is there with **Graphics > Graphics API** on
Vulkan, with the log of that run.
