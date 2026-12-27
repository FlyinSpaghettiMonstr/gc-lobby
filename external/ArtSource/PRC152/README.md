# HARRUS AN/PRC-152(V)2(C)

The model depicts the GPS-equipped handheld from the original U.S. AN/PRC-152 family, with the 15-key front panel, two top selectors, rear GPS antenna and short broadband whip. HARRUS and FALKON III are fictional marks. The serial number is illustrative. The battery, latch and housing share one fixed assembly at every level of detail. There is no battery bone, interior or release animation.

## Open the files

- [H152_PRC152.blend](H152_PRC152.blend) is the detailed assembly. Play frames 1–276 at 30 fps for the 9.2-second inspection. Frame 1 shows the assembled radio. The markers locate the function selector at 32, mode at 58, keypad at 96, backlight at 115, preset rocker at 126, volume at 151, PTT at 164, monitor at 179 and whip at 228. Frame 248 exposes the threaded TNC.
- [H152_Reforger.blend](H152_Reforger.blend) opens on the receiver at LOD 0. Unhide H152_Rig and assign H152_Controls_Preview in the Action Editor. Play frames 1–162 at 30 fps. Unlink the action and clear the pose before exporting. The GPS and whip are hidden at the origin for separate export. Use one LOD at a time for inspection.
- [Reforger](Reforger/) contains three rest-pose FBX files. Keep Data beside the FBXs. The packed Blender files open without external textures.

Both files use metres and display millimetres. The base centre is the origin, +Z is up and the inspection model faces −Y. The game source faces +Y. Move Radio in the inspection scene to place the assembly. To pose an individual control, work on a copy, unlink its inspection action at frame 1 and choose its **152 / [part] / Single** action. The blank LCD is a separate surface. No radio logic or readout is active.

## Inspect the lighting

In either file use **Material Preview** or **Rendered** shading. Set **Scene Properties → Custom Properties → Backlight** between 0 and 1. The saved manual setting is off. In the detailed scene, **Play LT cue** adds an automatic fade when the 2/LT key is pressed. At frame 125 you can see the lit panel. Disable the cue to compare brightness settings at that same frame.

The [PRC-152 student guide, page 27](https://studylib.net/doc/26288460/prc-152-manual) identifies 2/LT as the control for backlight intensity and contrast. The [manufacturer sheet](https://tcpremier.l3harris.com/pdf/datasheets/AN-PRC-152.pdf#page=2) specifies CARC Green 383. The finish is a photographic match to the supplied dark green example. The lit photo shows a TRI replica, so the yellow-green light guide, green silicone rims, dimmer legends and their relative brightness are visual approximations. All 15 front controls light together, including both ends of the PRE rocker. Housing markings, black key faces, selectors, side switches, antenna fittings and connector insulators remain unlit. The LCD stays blank.

## Control rig

The inspection model has 24 meshes, including 20 controls with individual pivots. The game rig has 23 bones, comprising i_root, the controls and two attachment sockets. Translate or rotate the control bones along local Y. Each weighted vertex follows one bone. The animation distances and the mode switch pivot are visual estimates.

| Inspection object | Inspection motion | Game bone |
| --- | --- | --- |
| Key0–Key9, KeyLeft, KeyRight, KeyEnter, KeyClear | +Y, 0.82 mm | i_key_0 through i_key_9, i_key_left, i_key_right, i_key_enter, i_key_clear |
| Preset | X, ±5° | i_preset |
| Volume | Y, ±6° | i_volume |
| PTT | +X, 1.20 mm | i_side_ptt |
| Monitor | +X, 0.85 mm | i_side_monitor |
| Channel | Z, 36° per position from SCAN | i_channel01 |
| Cipher | Z, 45° per position from CT | i_cipher |

The function dial has nine marked positions. The mode lever has three. Both selectors remain movable through LOD 2. The other controls have rigid weights at LODs 0 and 1. The distant key field uses texture detail. All LODs share the same attachment locations.

### Close inspection

Select a camera in the photographic studio collection and set it as the active camera. At frame 50, **152 / Audio joint** shows the stepped metal collar and its seal. **152 / Shoulder** shows the rounded casting and tether. **152 / DeckDetail** and **152 / Numbers** show the 3, 4 and 5 markings with 4 at the index. Use **152 / Keys** at frames 1 and 125 for the unlit and lit keypad.

The detailed model has one continuous casting under the keys and around the three front mounting pads. The rounded shoulder has a continuous UV layout. The front panel and key recess share the same paint finish and grain scale. Separate texture areas carry the brushed metal, moulded rubber, fabric strap and selector markings. The game meshes simplify the pad and collar shapes with distance.

At frame 1, use **152 / Backplate** for the ID plate and lower grip, **152 / Rear casting** for the GPS housing and data contacts, and **152 / Lower shoulder** for the pack joint. **152 / Side elevation**, **152 / Profile** and **152 / Rocker** show how the switches sit in the side panel. **152 / Tape** isolates the extended antenna blade.

The following distances are measured on the detailed mesh from the flat side panel to the outermost point of each control at rest. The physical depths were estimated from photographs. They are separate from switch travel.

| Part | Projection from panel |
| --- | ---: |
| PTT grip ridges | 4.43 mm |
| PTT guard | 3.34 mm |
| Volume rocker arrows | 3.34 mm |
| Monitor button | 2.04 mm |

### Antennas

In the inspection file, hide **Antenna** or **GPS** in collection 04 to see its socket. Hide both and use the **152 / GPS socket** camera to see both connectors. The whip turns and lifts in the demonstration. Its turn count and the concealed connector details are illustrative. The GPS has an independent pivot at its collar.

Align the separate FBXs to the following sockets with no local rotation or translation and unit scale. Keep both unweighted socket bones on import. Their origins are in the game radio's coordinate system.

| File | Socket | Origin in metres | Modelled height above seat |
| --- | --- | --- | ---: |
| [Antenna_H152.fbx](Reforger/Antenna_H152.fbx) | i_antenna | (−0.02170, +0.00725, +0.22935) | 342.90 mm |
| [GPS_H152.fbx](Reforger/GPS_H152.fbx) | i_gps | (−0.02134, −0.02925, +0.21893) | 54.61 mm |

### Geometry and surfaces

| Visual triangles | LOD 0 | LOD 1 | LOD 2 | LOD 3 |
| --- | ---: | ---: | ---: | ---: |
| [Receiver including LCD](Reforger/Radio_H152.fbx) | 5,020 | 1,818 | 214 | 92 |
| Broadband whip | 332 | 172 | 84 | 28 |
| GPS | 188 | 76 | 26 | 8 |
| **Assembled** | **5,540** | **2,066** | **324** | **128** |

The rear cover, case and fixed pack have separate UV islands. The cover mapping follows the curves below the GPS antenna. The six recessed rear fasteners use geometry in the inspection file and baked surface detail on the game meshes. The whip texture wraps once around the curved blade, with the seam on a narrow edge. Keep the new meshes and maps together because the atlas layout changed.

The detailed Blender file uses packed 4096² textures. The game materials use the following MatPBRBasic maps. BCR stores sRGB color in RGB and roughness in alpha. Keep the surface opaque. NMO stores linear DirectX normal XY in red and green, metalness in blue and ambient occlusion in alpha. The [EM textures](https://community.bistudio.com/wiki/Arma_Reforger%3ATextures) are 24-bit linear RGB. Black means no emission. FBX references the base color texture by relative path. Assign the NMO and EmissiveMap slots in Workbench.

| Surface | BCR | NMO | EmissiveMap |
| --- | --- | --- | --- |
| Housing, controls and antennas, 2048 × 2048 | H152_BCR.tif | H152_NMO.tif | H152_EM.tif |
| Blank LCD, 512 × 256 | H152_LCD_BCR.tif | H152_LCD_NMO.tif | H152_LCD_EM.tif |

Use **H152_LCD** on Radio_H152_LCD_LOD0 through LOD2 for the future display. Each quad has two triangles and uses the entire 0–1 UV rectangle. The visible area measures about 50.8 × 14.7 mm. Match its aspect ratio when drawing text. LOD 3 has a blank glass patch in the body atlas.

### Reforger integration

The maps define where the light comes through. The radio prefab can own the power state, brightness and timing. The installed Radio_RF_10_main.emat provides an example of a radio using MatPBRBasic and an EmissiveMap. Set a white emissive tint, calibrate EmissiveLV in the target scene and start the receiver's [ParametricMaterialInstanceComponent](https://community.bistudio.com/wikidata/external-data/arma-reforger/ArmaReforgerScriptAPIPublic/interfaceParametricMaterialInstanceComponent.html) with EmissiveMultiplier at zero. Use SetEmissiveMultiplier on that instance to drive both materials together. Restore zero on power-off. The installed Flashlight_base.et and SCR_FlashlightComponent.c illustrate this pattern.

The key carriers use a dedicated texture island. LOD 2 samples baked key legends and rims, and LOD 3 also samples the blank light guide in the main atlas. No extra geometry, light entity or third game material is required. These source files include the masks and Blender controls. The game will need its own material bindings, prefab and user input when the screen simulation is integrated.

Export the receiver group, all receiver and LCD levels, the rig and UBX_Radio_H152 together. The box uses ItemFireView and the gadget_metal game material. Export each antenna's four levels as its own FBX at the origin. Preserve custom properties, split normals, skin weights and triangulation. Disable added leaf bones and animation baking.

## Reference and validation

The [manufacturer’s 2015 catalog, printed page 198](https://w2hx.com/x/Harris/Catalogs/harris-product-catalog-2015.pdf#page=200) shows the 12011-2710-01 with a hook-and-loop strap for securing the folded blade. This model shows the blade extended and the strap fastened around the neck. The strap overlap and fine details of the audio collar are estimates from photographs. Use **152 / Keeper**, **152 / Blade**, **152 / Coupling** and **152 / Radome** for close views.

The [Army C4ISR guide, page 24](https://ordoteststorageaccount.blob.core.windows.net/cohort-website/Radio%20Systems%20Reference%20Guide.pdf#page=24) identifies the RT-1916 family, 12011-2710-01 short broadband antenna and high-capacity pack. The [student guide, pages 21–29](https://studylib.net/doc/26288460/prc-152-manual) describes the GPS version, 13.5-inch whip, keypad and switches. The [Marine Corps training material](https://www.trngcmd.marines.mil/Portals/207/Docs/FMTBE/Student%20Materials/FMST/Block3/FMST%20306%20SO.pdf#page=11) and [museum photograph](https://commons.wikimedia.org/wiki/File:Harris_PRC-152_multiband_radio.agr.jpg) informed control layout, connectors and surface details.

The [manufacturer data sheet](https://tcpremier.l3harris.com/pdf/datasheets/AN-PRC-152.pdf#page=2) lists 2.9 × 9.6 × 2.5 inches including battery and GPS. The model uses this as a nominal envelope. Its casting is 72.82 mm wide, the rear extension brings the casting depth to 62.83 mm, and the audio cap reaches 243.84 mm. The side buttons, cord, labels and mounted antennas project beyond the housing. The whip tip reaches 572.25 mm above the base.

The [USMC close-up of the left controls](https://www.dvidshub.net/image/7669435/1st-anglico-basic-course) and [manufacturer profile](https://w2hx.com/x/Harris/Catalogs/harris-product-catalog-2015.pdf#page=41) informed the relative heights of the PTT, guard, volume rocker and monitor. The [USMC rear view](https://www.dvidshub.net/image/1323899/philippine-and-us-conduct-close-air-support-training) informed the smooth upper cover, inventory label and recessed screws. The [Arctic Edge photograph](https://www.dvidshub.net/image/8267362/arctic-edge-2024-fox-2-14-marines-conduct-live-fire-crew-served-range) shows the side connector, ribbed latch and battery feet.

The [original accessory guide](https://electronicsandbooks.com/edt/manual/Hardware/H/Harris%20www.rfcomm.harris.com/Radio/an-prc-152-Accessories%20c20070710%20%5B8%5D.pdf#page=3) shows a removable GPS antenna. The tall profile follows the side view in [FM 6-02.53](https://www.eastcoastreflector.com/wp-content/uploads/2023/10/TACTICAL-RADIO-OPERATIONS.pdf#page=57). Its height is estimated from that illustration. A [later supply listing](https://www.gsaadvantage.gov/ref_text/47QTCA23D008C/0Z4NUT.3UV0PH_47QTCA23D008C.PDF#page=19) describes a shorter 1.5-inch GPS antenna. The model uses the taller silhouette. The rear plate layout and exact fastener locations are also estimates.

A separate visual review compared the reference photos with renders and checked the LODs. Revisions included switch clearances, the mode label, the cap tether, the grille shading, drum lettering and distant LCD finish. Blender 5.3.1 checks covered moving-part clearances, both FBX importers, socket positions, UVs, normals, skin weights and independent control travel. Enfusion Blender Tools checked LOD naming, density, reduction, materials and collision metadata. These are art sources. Workbench compilation, in-game LOD transitions, attachment prefabs, button events and display simulation are outside this delivery.
