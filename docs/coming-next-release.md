# Coming next release

Reported issues still being worked on. Each says what we know so far and what would help, so if you have the save
or the screenshot we're asking for, please add it to the issue.

### Two button prompts may still show Switch buttons ([#52](https://github.com/gminustwo/primerecomp/issues/52))

v0.1.0 draws the hints that show two buttons in one picture ("X + d-pad", "ZR / A") with your buttons, which may
cover the Charge Beam's "Press ZR / A to charge". If the Plated Beetle fight's lock-on hint or the Charge Beam's still
shows Switch buttons, a save right before the Plated Beetle, run once with `LARECOMP_LOG_GLYPHS=1`, plus
`primerecomp.log` and a screenshot of the hint, would help.

### Dark blocks around the map and dark edges in play on AMD RX 7000 / 9000 cards on Linux ([#53](https://github.com/gminustwo/primerecomp/issues/53), [#144](https://github.com/gminustwo/primerecomp/issues/144))

On an RX 7600 XT with Linux's RADV driver, the map screen showed dark 8 x 8-pixel blocks along the map's edges. v0.1.2
leaves out the map's edge-smoothing pass on RX 7000 cards with RADV, which made the map right for the reporter (its
edges are a little rougher there). RX 9000 cards (RDNA 4) showed the same on the map, and in play: near-black
stair-stepped pixels along every glowing edge - door rims, the arm cannon's stripes, holograms - from the
edge-smoothing pass over the visor's glow. v0.2.0 leaves out the map's pass on RX 7000 and RX 9000 cards with
RADV, and the glow's pass on RX 9000 cards; v0.2.1 leaves the glow's pass out on RX 7000 cards too
([#155](https://github.com/gminustwo/primerecomp/issues/155)), and v0.2.2 on the RDNA 3 chips in laptops and handhelds
(Radeon 780M and 890M: ROG Ally, Xbox Ally, [#179](https://github.com/gminustwo/primerecomp/issues/179),
[#189](https://github.com/gminustwo/primerecomp/issues/189)), which newer Mesa versions name by code name. The cause in
the driver is still unknown. If you still see the blocks or dark edges, please add your `primerecomp.log` to the issue.

### Black Samus, enemies and objects ([#149](https://github.com/gminustwo/primerecomp/issues/149), [#188](https://github.com/gminustwo/primerecomp/issues/188))

Samus' armor, enemies, crates and the gunship drawn black except for their glowing parts, on NVIDIA drivers 617 and
newer and on Intel graphics. v0.2.2 fixes the two causes we found: the models' light textures were read the wrong
way, which newer drivers turn black, and with Game memory at 6 or 8 GB the game's memory could grow past what the
graphics card can address, which turned models black after a while or stopped the game ("device lost",
[#180](https://github.com/gminustwo/primerecomp/issues/180)). Neither showed on our own PC, so if models still turn
black in v0.2.2, please add your `primerecomp.log` and an **F9** capture of the spot (zip up `build/f9_<frame>/`) to
#149.

### Rising lava in Magmoor Caverns doesn't stop or burn ([#54](https://github.com/gminustwo/primerecomp/issues/54))

In the narrow section on the way to the Phendrana Drifts elevator, the lava keeps rising out of bounds and touching it
does nothing. We're aware of it and know where it happens, so there's no need to send anything for this one.

### Audio pop going in and out of water ([#55](https://github.com/gminustwo/primerecomp/issues/55))

Since v0.0.11 the underwater sound filter fades in and out over 5 ms instead of switching instantly, which should
remove the pop. We couldn't hear or measure the pop in our own recordings, so please tell us whether it's gone.
v0.2.1 also removes a loud burst when surfacing ([#107](https://github.com/gminustwo/primerecomp/issues/107)): the
voice filters' state carried over when the underwater filter switched off.
