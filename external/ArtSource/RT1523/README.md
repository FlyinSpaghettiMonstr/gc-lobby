# L3HARRUS SYNCGARS RT-1523F

One ASIP receiver fits both the manpack carrier and the MX-12275 vehicle mount. The identification plates use a fictional L3HARRUS wordmark, an original round badge, the SYNCGARS name and illustrative serial numbers. The model keeps the equipment designations and panel legends so the drawings remain useful.

## Inspect the model

Open [H1523_RT1523F.blend](H1523_RT1523F.blend) in Blender 5.3.1. Play frames 1–1200 at 30 fps for a 40-second inspection. The camera switches automatically. Press Numpad 0 to leave the camera for a free view. Use Material Preview or Rendered shading to see the empty LCD illuminate. All required maps are packed.

| Frame | What to inspect |
| ---: | --- |
| 1 / 42 | Blank display with power off and on |
| 52–207 | All 16 keys in reading order, each with 1.05 mm of inward travel |
| 262 / 358 | Selector cap off its spindle, then battery outside the side opening |
| 446 / 481 | Whip seated, then bent through 90° with the chassis flat |
| 515 / 546 | Handset resting on the case, then raised with push-to-talk depressed |
| 647 / 714 | Upright receiver, then buckled manpack |
| 831 / 881 | Slide into the vehicle mount and secure the front retainer |
| 907 / 912 | Assembled mount and the underside of the isolator plate |
| 1100 / 1200 | Prone and upright poses with the carrier fastened and the whip pointing up |

### Pose a part

At frame 1, select **Radio** in the Outliner and open **Object Properties → Custom Properties**. Each of the 35 controls runs from 0 to 1. Start with every control at zero. The manual setting and the inspection track combine by taking the higher value. Clear manual settings before playing the full timeline again. The sliders are independent, so select compatible parts and open the hatch before moving the battery.

| Pose | Set these controls to 1 |
| --- | --- |
| Catalogue position | Standby |
| Second reference photo | Power, Antenna, Bend whip, Handset |
| Pick up and key the handset | Keep the preceding pose and add Lift handset and PTT |
| Upright manpack | Antenna, Carrier, Close flap, Upright |
| Prone manpack | Antenna, Carrier, Close flap, Bend whip |
| Locked vehicle mount | Mount, Retain, Breaker, Power |

- **Power** rotates the selector through SQ to ON and lights the blank panel. Leave **Standby** at zero when using Power. **Remove knob** withdraws the cap by 41 mm while leaving the spindle on the radio.
- **Antenna**, **Handset**, **Carrier** and **Mount** use zero to hide the module. Use 0.001 for the withdrawn position and 1 to seat it. **Bend whip** sets the bend and **Swivel** turns its plane through one revolution.
- **Handset** seats the cable plug. **Lift handset** moves the phone independently. For a different grip, reveal the **Handset** empty under **Pick up** and adjust its local transform. The deforming lead follows both sockets. Its intermediate path is posed, so check it again after large edits.
- **Release clips** compresses the buckle tabs. **Retain** engages the vehicle clamp and thumbscrew. **Breaker** and **Remote** operate the two switches on the mount.

For an individual clip, work on a copy. At frame 1, unhide **Inspection** and unlink **00 / Complete inspection** in the Action Editor. Select **Radio**, assign one of the 52 individual actions and scrub its range. Use a free view or remove the camera markers on that copy. The hand, antenna, carrier and vehicle sequences include separate installation and withdrawal motions.

## Game source

[H1523_Reforger.blend](H1523_Reforger.blend) contains two scenes with shared mesh data. Both files use metres with millimetres displayed. The Z axis points up. The detailed model faces −Y. The game model faces +Y and takes its origin from the front casting.

1. **01 / Reforger meshes** opens on the receiver and LCD at LOD 0 in bind pose. Toggle the eye icons in the Outliner to inspect a loose part or a different level. Keep the LCD and body on the same level. Set **Scene Properties → Custom Properties → Backlight** to preview illumination. Unhide an armature and assign a matching preview action for isolated motion. The rigs have 28 such actions in total. Unlink the action and clear the pose before export.
2. **02 / Assembled inspection** plays the same 1,200 frames using the game meshes. Use Numpad 0 for the cut cameras. Set **Scene Properties → Custom Properties → LOD** to 0, 1, 2 or 3. The Placement actions move the separate modules. The Inspection actions drive the joints, including the ten-joint gooseneck and the 28 sections of the cord.

The seven [Reforger FBXs](Reforger/) are **rest-pose exports**. Keep [Data](Reforger/Data/) alongside them. Animation, cameras and preview lighting live in the Blender files. Each module can be imported separately.

| Visual triangles, excluding collision | LOD 0 | LOD 1 | LOD 2 | LOD 3 |
| --- | ---: | ---: | ---: | ---: |
| [Receiver and LCD](Reforger/Radio_RT1523.fbx) | 33,592 | 6,350 | 866 | 254 |
| [MX-12275 mount](Reforger/Mount_MX12275.fbx) | 31,342 | 8,344 | 1,200 | 352 |
| [ASIP carrier](Reforger/Carrier_ASIP.fbx) | 16,120 | 3,836 | 616 | 156 |
| [AS-3683 whip](Reforger/Antenna_AS3683.fbx) | 4,080 | 1,472 | 200 | 96 |
| [H-250 handset](Reforger/Handset_H250.fbx) | 9,158 | 2,022 | 368 | 152 |
| [U-229 plug](Reforger/Plug_U229.fbx) | 2,584 | 628 | 60 | 36 |
| [Retractile lead](Reforger/Lead_H250.fbx) | 6,296 | 3,896 | 428 | 166 |

The high-detail inspection assembly has 507,142 triangles across all seven parts. The mount and the carrier are alternatives. LODs 0 and 1 use individual moving keycaps, a removable cell and an open coil. LODs 2 and 3 carry the key faces in the texture, omit the battery interior and simplify the cord to a ribbed sleeve. All four levels retain a separate LCD, the antenna bend and a detachable selector cap. Ten ItemFireView boxes cover the rigid modules and pouch. The flexible lead has no rigid collider.

### Attachments and pivots

These are local game-space coordinates in millimetres, relative to each module's `i_root`. Use the socket bones as placement points.

| Host | Socket | X, Y, Z | Attachment |
| --- | --- | --- | --- |
| Radio | `i_antenna` | +46.01, +20.00, +14.62 | Antenna root |
| Radio | `i_audio` | −48.39, +26.15, −21.14 | Plug root at the lower front socket, as in the supplied photo |
| Radio | `i_display` | −2.00, +13.62, +14.73 | Centre of the blank panel |
| Vehicle tray | `i_receiver` | 0, 0, 0 | Radio root with unchanged orientation |
| Carrier | `i_receiver` | 0, 0, 0 | Radio root turned +90° about global X relative to the bind pose |
| Plug | `i_cable` | 0, +54.70, 0 | Lead start |
| Handset | `i_cable` | 0, −1.00, −77.95 | Lead end |

- The 16 local-Y key joints are `i_key_1` through `i_key_9`, `i_key_0`, `i_key_freq`, `i_key_ofst`, `i_key_time`, `i_key_menu`, `i_key_sto` and `i_key_batt`. The remaining receiver controls are `i_selector`, its child `i_cap`, `i_door` and `i_battery`.
- Bend the ten chained joints `i_flex_01` through `i_flex_10` by up to 9° apiece about local X for the supplied prone pose. Turn the module at its root to change the bend plane.
- The phone's `i_ptt` travels 1.46 mm. The lead extends 499 mm along +Y in bind pose. Its 28 independently positioned joints run from `i_lead_00` to `i_lead_27`. Use the assembled scene's lead action as the reference for bend, twist and stretch.
- The pouch uses `i_flap`, `i_clip_l` and `i_clip_r`. The tray uses `i_clamp`, `i_thumbscrew`, `i_breaker` and `i_remote`.

### Surface maps and display

The receiver and mount have separate 4096² sets. The carrier and handset each have a 2048² set. The plug and cord share the handset maps. The antenna uses 1024² maps. BCR stores sRGB base colour with roughness in alpha. NMO stores linear DirectX tangent-space normal XY, metalness in blue and ambient occlusion in alpha. Treat the surfaces as opaque. Blender handles the normal-map Y conversion.

The LCD has its own 1024 × 256 set and an independent **Surface** UV covering 0–1. The detailed panel measures 49.7 × 14.55 mm behind a 48.5 × 13.46 mm opening. Leave room for the rounded bezel when adding a readout. The supplied `LCD1523_EM.tif` is a plain warm backlight colour for engine setup. The preview controls emission directly. No characters are baked into the display.

### Reference choices and limits

- The two supplied photos establish the bare receiver and the bent-whip pose with the phone resting on the case. The [manufacturer's data sheet](https://www.l3harris.com/sites/default/files/2021-01/cs-tcom-sincgars-rt-1523-vhf-radio-datasheet.pdf) and [additional case photographs](https://www.ebay.com/itm/287000172783) informed the casting, lid and protected front corners.
- [TM 11-5820-890-10-8, sections 2.2–2.3](https://www.liberatedmanuals.com/TM-11-5820-890-10-8.pdf#page=33) shows the ASIP connections, manpack components and physical data. The receiver measures 135 × 256 × 87 mm in width, depth and height. Table 2-1 lists conflicting width units for E/F. We used the 5.3-inch figure rounded to 135 mm. The ASIP uses the internal battery compartment. The short [AS-3683 whip](https://prc68.com/I/Images/AS3683.jpg) measures 1,049 mm straight.
- [The same manual, section 2.10](https://www.liberatedmanuals.com/TM-11-5820-890-10-8.pdf#page=63) documents the single ASIP radio mount. The MX-12275 measures 236 × 285 × 190 mm. The [assembly view](https://www.liberatedmanuals.com/TM-11-5820-890-20-1.pdf#page=194) and [exploded view](https://www.liberatedmanuals.com/TM-11-5820-890-20-1.pdf#page=208) informed the rear riser, skid pads, retaining screw, four shock mounts, ground straps, base holes and fasteners.
- The [Electro-Voice H-250 drawing](https://products.electrovoice.com/binary/H-250%20AU%20EDS.pdf) and [Ultralife handset sheet](https://www.arrowmid.com/wp-content/uploads/2019/05/H-250U-HANDSET.pdf) informed the handset dimensions, transducers, switch and retractile lead. The carrier follows the [Tactical Tailor ASIP pouch](https://tacticaltailor.com/asip-radio-pouch/) with rear straps, side webbing and a central retaining flap. It is the radio pouch only. A full rucksack, vehicle, external wiring harness and vehicle aerial are outside this assembly.

The exterior is a visual reconstruction. The under-panel geometry, fabric folds, contact depths, cable path and control travel are estimates where photographs or drawings do not give dimensions. Each FBX was reimported in Blender to check the skeleton, mesh levels, skin weights, UVs and collision proxies. Workbench import, switching distances, runtime bindings, character poses and display logic remain separate integration work.
