# Markoni H4855 · PRC-343

## Inspect the game model

Run `blender --background M343_H4855.blend --python review_reforger.py -- <new-file.blend>` in this directory. Choose a new output file outside the addon. This builds a portable inspection copy from the exported FBXs and packs the game BCR and NMO maps. The inspection scene opens at frame 175 with the switch pack turned against the back of the set. Scrub to frame 1 for the assembled radio, 78 for channel 10 and full volume, 127 for screw release, 220 for the selector and 266 for refitting. The **Four LODs** scene shows all four models at the same scale, highest detail on the left. The character grip runs in Reforger.

## Original modelling scene

Open [M343_H4855.blend](M343_H4855.blend) in Blender 5.3.1. Press Space in camera view for a 9.8-second demonstration at 30 fps. To examine an individual part, pause, exit camera view with Numpad 0, select the part in the Outliner and press Numpad Period. The source opens assembled. Frame 165 presents both contact faces and frame 188 looks into the block selector.

## Controls

| Mesh | Motion in local coordinates | Demonstration frames |
| --- | --- | --- |
| Radio | Moves the complete assembly. The inspection turn uses Z. | 1–294 |
| Volume | Rotate about Z. The preview moves from off through two 45° steps. | 29–45 |
| Channel | Rotate about Z. Three 22.5° steps advance the numbered skirt. | 49–68 |
| PTT | Press 0.94 mm along −X, then release. The bezel stays on the pack. | 88–103 |
| CaptiveScrew | Unscrew along +X. The screw remains on the pack. | 112–133, 251–273 |
| SwitchPack | Rock the foot outward around the top catch, lower and lift away. PTT and CaptiveScrew follow. | 133–165, 220–251 |
| BlockSelector | Rotate the blue insert −22.5° around X per clockwise step. The fixed 0–F scale belongs to ContactCarrier. | 187–194 |
| Antenna | Unscrew along +Z from AntennaSocket. Hide just the antenna to inspect the recessed socket. | Separate action |

The antenna has an optional saved action named **343 / Unscrew antenna**. Assign it to Antenna in the Action Editor to preview removal and refitting over frames 1–108. For isolated edits of the other controls, unlink their demonstration actions at frame 1 in a working copy. The part origins are the mechanical pivots. The pack carries the keyed five-contact headset socket and the printed circuit board. The twelve leaf contacts and the block switch remain on the receiver.

## Scale and finish

The model uses metres with millimetre display units, a −Y label face and Z = 0 at the foot. It measures 137 × 90.06 × 25.51 mm without the aerial. The 60 mm antenna includes the recessed plug. Its seat is at (−34.45, −1, 111.65) mm and the installed tip reaches 171.65 mm. The branding and serial markings are fictional. Markoni substitutes one letter in the early manufacturer's name.

The single Principled material uses two packed 4096 × 4096 textures. M343_BCR contains sRGB colour and roughness in alpha. M343_NMO contains DirectX tangent X and Y, metalness and an unoccluded alpha channel. The shader converts the normal for Blender. Lighting supplies the contact shadows. Repeated finishes share UV space. The plate, foil tags, scale, PCB and dials have dedicated regions. The surface grain, scuffs, printing and barcodes were authored for this model.

## Physical references

- The [H4855 operator card](https://fccid.io/m/964cacbd4f639a933cfb4b43234ede3ddca1037657d57bb3d5aad595943e9fa7.pdf) identifies the top controls and push-to-talk switch. The [2004 equipment report, page 6](https://fccid.io/m/ca96fb7bbf2622b2bb88201ca3e00df358493cd3c8da7561107fbb4bc4eead4a.pdf#page=6) gives approximate dimensions and the antenna length.
- [Green Radio](https://greenradio.de/e_h4855.htm) distinguishes the ordinary single switch pack from the dual unit used for a second radio. Its [front and rear photographs](https://greenradio.de/bilder3/b_h4855a.jpg) guided the moulded battery symbols and silhouette. The chosen single-PTT pack matches the detached user reference. Procurement counts by variant were unavailable.
- [Crypto Museum](https://www.cryptomuseum.com/radio/selex/prr/index.htm) and [Brooke Clarke's equipment notes](https://www.prc68.com/I/Bowman.shtml) show the detachable module, block selector and removable SMA antenna. The [stub photograph](https://www.prc68.com/I/Images/BowmanAntw.jpg) guided the taper, three grooves and tip.
- [PA3ESY](https://www.pa3esy.nl/military/nl/H4855/html/H4855.html) supplied close views of the [selector](https://www.pa3esy.nl/military/nl/H4855/pics/_MG_9944.jpg), [springs](https://www.pa3esy.nl/military/nl/H4855/pics/_MG_9946.jpg), [mating board](https://www.pa3esy.nl/military/nl/H4855/pics/_MG_9945.jpg) and [connectors](https://www.pa3esy.nl/military/nl/H4855/pics/_MG_9938.jpg).

## Review scope

This is a high-detail, 12-mesh art source with 155,182 visual triangles. Checks covered packed-file readback, UV triangle areas, open edges, close-range Cycles views and 1,108 moving-part clearance tests sampled on the demonstration timeline. Fixed inserts and concealed mounting surfaces overlap within individual meshes. Switch travel, fastener turns, the catch, radii and hidden features are photo-based approximations. The model omits internal electronics and battery servicing.

The Blender actions are for inspection. This source is outside the Workshop release. The Reforger export is in [Reforger](Reforger/). Run Blender 5.3.1 in background mode with this blend and `--python export_reforger.py` to regenerate the two FBXs and the BCR and NMO textures. The Blender exporter adds matched moulding grain, roughness variation and dielectric control surfaces. It preserves the metal hardware and rebuilds the bevel normals on both knobs. The export retains the inspection source unchanged.

The game meshes separate the SMA stub from the skinned receiver. Separate normals at planar boundaries keep the AA recesses and screw surround flat in game. The case, switch pack, moulded details and lip use a muted green variant of the source finish. The radio prefabs, controls and compiled materials live in Voice Volume Slider.

| LOD | Receiver triangles | Antenna triangles | Combined |
| --- | ---: | ---: | ---: |
| 0 | 91,425 | 4,956 | 96,381 |
| 1 | 46,857 | 2,076 | 48,933 |
| 2 | 2,532 | 604 | 3,136 |
| 3 | 1,032 | 156 | 1,188 |

`lod_geometry.py` builds the two distant receivers from the housing and pack outlines. The cover projections bake the two tags, plate, ribs and seam onto the low-detail surfaces. Each level keeps a separate antenna taper and tip. The close meshes have recessed dial fasteners and sixteen evenly spaced skirt positions. The [close-up of the controls](https://www.pa3esy.nl/military/nl/H4855/pics/_MG_9937.jpg) shows the side hardware and two moulded case indices. The socket depths and angular registration are modelling choices.
