# MPU5 S-band radio and accessory kit

Open [MPU5.blend](MPU5.blend) in Blender 5.3.1. The file contains a detailed, animated radio in **Field kit** and a six-view accessory display in **Equipment lineup**. Both scenes use the same source geometry and packed PBR maps. All controls work with Python auto-execution disabled.

## Inspect the equipment

In **Field kit**, orbit the model in Material Preview or press **Numpad 0** for the inspection cameras. **Space** plays 2,580 frames at 30 fps. **F12** renders the current shot with the scene lights and Cycles. The timeline has 37 camera markers. The text block **START HERE** contains the frame list.

| Frame | View or motion |
| ---: | --- |
| 1, 114 | Complete 6.8 configuration and back plate |
| 159, 195, 280, 315 | Interlock, lit status lens, removed selector cap and the dial at a low angle |
| 327–452 | Four captive screws and the detachable S-band module |
| 453–567 | Side release, quarter turn and removal of the battery |
| 568–748 | Independent antenna flex, collars, GPS stub and exposed connector deck |
| 749–1029 | Pouch insertion, elastic retention, buckle tabs and antenna fitting |
| 1030–1224 | Side plug, remote connector and flexible lead |
| 1225–1509 | Two PTT buttons, paired group and volume knobs, rear clip and dismounted assembly |
| 1510–1682 | Bare receiver moving into the RB9 and the front retainer closing |
| 1683–2034 | Bracket seated in the Voyager 2 Slim, keeper secured and KVMA fitted |
| 2078 | Front heat sink and 22-contact interfaces |
| 2125, 2228, 2288 | 10 W field assembly, withdrawn PT5 and open SIM tray |
| 2319–2461 | Short antenna set, centre coupling and removable headset adapter |
| 2462–2580 | Wrapped PTT, both button strokes and the compact cable drape |

Choose **Equipment lineup** from the Scene dropdown, enter camera view and use the arrow keys. Frame 1 shows the complete spread. Frame 2 compares the two carry options. Frames 3–6 isolate the carrier, field kit, vehicle mount and loose parts. Hide **91 / Backdrop** to inspect the reverse side. Rigid pieces link to the source meshes. Deformed parts keep a snapshot of the indicated inspection frame.

## Pose the radio

At frame 1 select **Radio** in **00 / Controls**. Open **Object Properties → Custom Properties**. Set **00 Manual only** to 1 to work independently of the timed inspection. Reset it and all manual controls to zero before playing the inspection again. The 66 equipment controls have tooltips. Most range from 0 to 1.

Start each row from the neutral pose. Set the listed properties to 1 unless specified.

| Configuration | Radio properties |
| --- | --- |
| Standard 6.8 pack and long whips | All equipment controls at zero |
| Dismounted or pack-mounted | 05 Show carrier, 06 Show Dual PTT |
| Bare chassis | 02 Stow battery, 04 Stow on all three chains and GPS |
| Receiver in the RB9 only | 08 Vehicle fit |
| Complete vehicle mount | 08 Vehicle fit, 09 Two-slot chassis, 10 Power plate |
| Compact 10 W kit | 11 Field set |
| Compact kit without the wrap or headset adapter | 11 Field set, 11 Remove wrap, 11 Stow adapter |

- **Selector.** Power selector uses −1 for the red Z legend, 0 for OFF and 1–8 for the numbered stops. The retainer, cap, interlock and lens have separate controls. The spindle remains in place when the cap lifts off. Status light uses 0 for off, 1 for blue and 2 for green.
- **Antenna chains.** Each threaded collar, lift, flex and visibility control works in both antenna sets. The upper radiator stays rigid. The bending section lies between the collars and radome. The GPS stub has its own coupling and lift.
- **Carrier and remote.** For the complete transition use the sleeve and buckle actions with the antenna deck clear. The retention arc follows the released buckle. Each talk-group dial has stops 0–15 and a separate volume ring. The two buttons travel independently. The remote and connector poses drive the tether. Return the remote to rest before disconnecting the plugs.
- **Mount.** Use the retainer screw and bar before sliding out the receiver. Move the keeper before withdrawing the bracket. The vehicle pose hides the battery, local whips and wearable hardware. The second bay stays empty.
- **Field accessories.** The side wheel, withdrawal, tray, wrap, remote and headset adapter have separate controls. The field option uses the receiver, pack shell, GPS, PTT and cable already present in the standard assembly. The alternate print layer changes the 10 W and 7.0 markings.

For a short motion, set **Manual only** to 1 and assign one of the 67 numbered radio actions to **Radio** in the Action Editor. Examples include **01 / Detent check**, **04 / Strip deck**, **06 / Dual PTT check**, **07 / Seat radio in RB9** and **09 / Compact field set**. The separate inspection action belongs to **Playback**. Clear the short action and reset the properties to return to the timed cameras. Sliders can be combined freely, so incompatible poses can intersect.

## Reforger art source

[MPU5_Reforger.blend](MPU5_Reforger.blend) contains the game meshes. The **01 / Reforger meshes** scene keeps each module at its own bind origin. The receiver opens at LOD 0. Reveal a single module and detail level with the Outliner eye icons. Assign a clip with the matching module prefix to its armature. Clear the action and pose before exporting. Scene properties control the status lens and alternate print UVs.

In **02 / Assembled inspection**, use **Numpad 0** and play the same 86-second camera sequence. Set the scene's **LOD** property to 0, 1, 2 or 3. Placement empties move complete units. The armatures move parts within each unit. Both sides of a paired motion, such as the lifted remote and its tether, have matching clips. The game file contains 67 local skeletal action assets.

[Reforger](Reforger/) contains 15 independent rest-pose FBXs, four mesh levels per module and 24 simple UBX shapes. Motion clips live in the Blender files. Each FBX retains the skeleton, skin weights, sockets and relative texture paths. The indicator is a separate receiver surface. One long-whip FBX serves all three sockets. A single short-whip FBX serves both outer sockets. Small flexible accessories omit collision boxes.

| Assembly | LOD 0 triangles | LOD 1 | LOD 2 | LOD 3 |
| --- | ---: | ---: | ---: | ---: |
| Receiver with lens, battery, GPS and three long whips | 46,270 | 5,882 | 1,068 | 788 |
| Dismounted kit including carrier, remote and lead | 82,226 | 10,860 | 2,816 | 1,974 |
| Compact kit including PT5, wrapped remote and adapter | 74,802 | 8,762 | 2,588 | 1,760 |
| Receiver, RB9, Slim and KVMA | 71,262 | 8,024 | 1,216 | 1,064 |

These counts include all displayed mesh instances and exclude UBX shapes. LOD 0 is intended for close inspection. The lower levels progressively move fine detail into the maps and simplify outlines.

### Mounts and materials

Coordinates in the game source use +Y forward and +Z up. A Blender unit is a metre, with lengths displayed in millimetres. The receiver origin is on its bottom mating plane. The detailed inspection scene faces −Y. Account for this half-turn when comparing transforms.

| Parent | Attachment bones |
| --- | --- |
| Radio_MPU5 | i_battery, i_antenna_1, i_antenna_2, i_antenna_3, i_gps, i_video, i_ptt, i_data, i_rop |
| Antenna variants, battery and PT5 | i_socket, i_terminals and i_port on the corresponding module |
| DualPTT_MPU5 | i_headset, i_usb and i_lead |
| Cable_PTT_MPU5 | i_jack and i_ptt_unit, parented to the animated ends |
| Carrier_MPU5 and Bracket_RB9 | i_receiver on each |
| Voyager_2_Slim | i_bay_left, i_bay_right, i_adapter_left, i_adapter_right |
| Adapter_KVMA | i_dc_in |

[Reforger/Data](Reforger/Data/) contains five pairs of channel-packed TIFFs. **MPU5** uses 4096² maps for the chassis, RF module, battery, antennas, PT5 and indicator. **DualPTT** includes the remote, its tether, wrap and headset adapter. **Carrier**, **RB9** and **Slim** cover the fabric and vehicle components. Slim includes KVMA. These four accessory sets use 2048² maps.

- **BCR** uses sRGB base colour in RGB and linear roughness in alpha.
- **NMO** uses linear data. Red and green are the DirectX tangent-space normal components, blue is metalness and alpha is occlusion. The Blender shader inverts the green channel for its normal convention.
- **Surface** is the default UV layer. **Field** substitutes only the relevant print islands on the radio and pack. Both read the same image pair. A target material must select the appropriate UVs to show the alternate print. Treat the status lens as a separate emissive surface in an engine material.
- The finish is clean, with fine surface roughness and no repeated wear mask. Studio lights, the backdrop and the inspection cameras stay out of the FBXs.

The files are source artwork under `external`. Runtime prefabs, materials, animation graphs and in-game behavior are outside this package. The source and FBX round trips were checked in Blender. No Workbench or multiplayer validation is claimed.

## Reference basis and limits

The supplied front, side, rear, top and bottom photographs establish the older S-band appearance. The second field photograph establishes the 10 W and 7.0 markings, antenna silhouette, wrapped remote and side accessory. The smartphone is omitted. These configurations share one receiver. The dismounted arrangement models the radio carrier and its retention hardware. A full rucksack and a vehicle interior are outside the assembly.

- Persistent Systems publishes the [chassis dimensions and interfaces](https://persistentsystems.com/mpu5-specs/) and the [S-band module family](https://persistentsystems.com/wp-content/themes/persistensystems/pdf/03EN070_MPU5_Spec_Sheet_Rev_Q.pdf#page=2). The nominal chassis measures 67 mm wide, 38 mm deep and 117 mm high before fittings. The printed band limits follow the photographed labels.
- The [MPU5 Basic Operator Manual](https://manuals.plus/m/5df809324eb0ce539720b64523666b3ee78b98df4ae876884e5f4c124b3173b2_optim.pdf#page=21) illustrates the removable RF module, antenna couplings, battery latch and side plugs. The [earlier operator manual](https://www.manualslib.com/manual/1504660/Persistent-Systems-Wave-Relay-Mpu5.html) shows the dial and its interlock.
- [Persistent Systems' design overview](https://persistentsystems.com/mpu5-design/), the [U.S. Army field trial](https://www.army.mil/article/222056/mpu5_radio_rakkasan_tested) and [field photographs](https://www.ncsi.com/wp-content/uploads/2020/10/03EN067-Rev.-E.pdf) establish body-worn use. [Beez Combat Systems](https://www.beezcombatsystems.com/products/radio-pouch-mpu5) and [Platatac](https://platatac.com/products/platatac-mpu5-radio-pouch) supply compatible pouch references. The fabric and retention assembly is a visual interpretation.
- The [Dual PTT accessory sheet](https://persistentsystems.com/wp-content/themes/persistensystems/pdf/03EN205_Dual_PTT_Rev_C_.pdf#page=2) identifies the controls, CBL-PTT-0001 lead and CBL-PTT-0003 headset adapter. The [PT5 sheet](https://persistentsystems.com/wp-content/uploads/2025/04/03EN519-PT5-Spec-Sheet-Rev.-B.pdf#page=2) and [PT5 guide](https://manuals.plus/m/22af9c807f4710322037552e0e2798d034c320feb42bdc2290c61a1f92affb90) show the side mounting arrangement, thumb wheel and tray.
- The [Klas bracket catalogue](https://www.klasgroup.com/wp-content/uploads/datasheets/Voyager_Radio_Brackets_datasheet.pdf#page=2) identifies RB9 as the single-MPU5 bracket. The [Voyager 2 Slim](https://www.klasgroup.com/wp-content/uploads/datasheets/Voyager_2_Slim_datasheet.pdf#page=2) and [KVMA plate](https://www.klasgroup.com/wp-content/uploads/datasheets/KVMA_1.0_datasheet.pdf) provide the chassis and rear power interface. This depicts one supported vehicle arrangement. Public photographs leave the detailed internal rail geometry uncertain.

This is a visual reconstruction. Hidden interfaces, fastener depth, thread turns, travel, cable routing and the exact secondary antenna models are estimated. The 7.0 configuration reuses the pack shell. Inventory numbers, code graphics and some fine warning text are illustrative. The cap removal and internal detail are for animation. The model does not simulate radio electronics or certify a physical fit.
