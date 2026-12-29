# Field antennas for Voice Volume Slider

The **COM201B** is the light kit for a moving team. The **OE-254/GRC** is the taller option for a prepared site with room for the guys. Both go inside an existing backpack. Put the kit on the ground to assemble it. Dismantling releases its radio connection and returns the inventory item.

| Kit | Packed form | Mass | Model height | RF height | Deploy / recover |
| --- | --- | ---: | ---: | ---: | ---: |
| COM201B | Two antenna sections, three legs and coiled feed strapped together | 4.54 kg | 2.67 m | 0.94 m | 6 / 4 s |
| OE-254/GRC | Four-strap olive transit roll | 19.34 kg | 12.0 m | 9.50 m | 30 / 14 s |

Use flat ground for the tall mast. Its eight guys share four stakes about 7.45 m from the base. The anchors are part of the mesh and do not adjust individually to terrain. The close model uses 4 mm braided olive cord with dark tensioners. The diameter is a visual estimate. The separate GuyCord material repeats along each line and preserves the weave without stretching the main atlas. The farthest mesh drops the guys.

## Inspect in Blender

Open [FieldRelay.blend](FieldRelay.blend) in Blender 5.3.1. Keep the [shared RT-1523 maps](../RT1523/Reforger/Data/) and [antenna maps](Reforger/Data/) at their relative paths. Use Material Preview or Rendered shading.

| Scene | Useful frames |
| --- | --- |
| 01 COM201B | 1 packed, 120 loose parts, 355 feed connector, 424 deployed |
| 02 OE-254 | 1 roll, 233 feed cone, 299 full mast, 351 tensioner, 379 braid |
| 03 Relay | 39 packed sets, 150 jumper, 331 connected site |
| 04 Reforger sources | Export meshes and rigs |

Each FBX contains five levels of detail. Signal uses 2048 × 2048 textures. GuyCord uses 128 × 1024 with a 100.53 mm longitudinal repeat. BCR stores sRGB base color and linear roughness in alpha. NMO stores normal XY, metalness and ambient occlusion as linear data.

## Use in Slider

This directory is external source art. GC Lobby loads none of the prefabs. The target is the Slider development addon with both the RT-1523F assets and the Radio Simulation field antenna and paired relay components. The test build combined the ASIP snapshot at 1de0952a with the radio workspace based on 56dd2197 and its in-progress field scripts. Neither backend scripts nor test helpers are included.

1. Copy the contents of [Reforger](Reforger/) into **Assets/Items/Equipment/Radios/FieldRelay/** in Slider.
2. Copy the [Slider](Slider/) tree to the Slider addon root, preserving its paths and removing the final **.txt** suffix on each file. That suffix keeps engine metadata inactive in the Lobby project. Preserve the resource IDs.
3. In Workbench, rebuild the four TIFs before the eight FBXs. Reopen the project to refresh the resource database. The compiled overlay contains the same files with these steps already applied.
4. Use **Kit_COM201B.et** or **Kit_OE254.et** for inventory. **Antenna_COM201B.et** and **Antenna_OE254.et** are the deployed variants. **Radio_RT1523_Field.et** opts into the external feed without changing the original radio.

A single antenna feeds one compatible radio. For retransmission, distribute **Station_Packed.et** and two antenna kits among the team or vehicle cargo. The station item contains two sets and the CX-13298 jumper. Assemble it, assign separate channels and patch an antenna to each side. Packing either antenna breaks that side. No particular player count is enforced.

### Interface and scope

- The stock multipart actions exchange kit and deployed prefabs. Inventory sizes and action times are compressed for play. The heavy roll fits a stock medium ALICE with space cleared.
- **GRAY_GroundAntenna** exposes a radio-side BNC adapter and 30,000–88,000 kHz limits. The deployed rigs expose **i_rf**, **i_feed** and **i_cable**. The light and heavy models use 10 and 24.38 m of cable respectively. The current simulation leaves 9.06 and 14.88 m of ground reach. RF heights, net gain settings (−0.5 and −1.85 dBi) and the light cable length are gameplay estimates.
- **GRAY_Retransmitter** uses independent A/B feeds. The sets use single-channel VHF-FM, **FM_VOICE** and **ANALOG_FM** at 30.000–87.975 MHz in 25 kHz steps. The radio determines modulation. An antenna passing a frequency does not imply that the radio supports that channel or waveform.
- **i_antenna_a/b** and **i_audio_a/b** mark the station sockets. The jumper is visible in game. **Link_Coax** and **Link_CX13298** have flexible rigs for presentation. The Blender scene illustrates the connections with 2.4 m leads. Live cable geometry between separately placed objects is outside this asset package. Slider owns propagation, routing and replication. Stock Conflict tower coverage would give a passive antenna an independent network role.

### Verification

In a separate Workbench Play world, the native inventory and action handlers exercised storage, assembly, cable reach, disconnect and recovery. Both station sides linked at 46/58 MHz. Matching channels, insufficient separation and an unplugged side each blocked readiness. At 32 MHz the relay accepted an FM voice fixture and rejected AM, digital and hopping fixtures. A wider test radio could tune to 125 MHz only after unplugging the field antenna. These checks exercised connection state directly. Multiplayer voice, persistence and timed player input remain unverified.

## References

- [CAES COM201B specifications](https://caes.com/sites/default/files/documents/productbrief-COM201B.pdf#page=2), [loose parts](https://i.ebayimg.com/images/g/m94AAOSwcMtno7V5/s-l1600.jpg) and [assembly card](https://i.ebayimg.com/images/g/0A8AAOSwtKNno7V6/s-l800.jpg) informed the tripod, sections and hardware. [California Guard training](https://www.dvidshub.net/news/374183/cal-guards-143rd-mps-undergo-communications-training) documents both ground and mast use.
- [Army TM 11-5985-357-13](https://www.radiomanual.info/schemi/Surplus_Accessories/OE-254_antenna_serv_user_TM11-5985-357-13_1991.pdf#page=20) shows the mast, anchors, snubbers and packed equipment. See also the [Army Reserve field photos](https://www.dvidshub.net/image/7339421/350th-cacom-army-reserve-soldiers-train-antenna-emplacement) and [RAMI dimensions](https://www.rami.com/wp-content/uploads/2018/05/OE-254-GRC.pdf).
- [Marine Corps communications training](https://www.trngcmd.marines.mil/Portals/207/Docs/TBS/B180231XQ-B280385%20Communications%20Equipment%20I%20and%20II.pdf#page=30) discusses kit handling. [Army TM 11-5820-890-10-8, section 4.9a](https://www.manuallib.com/download/2023-10-15/TM%2011-5820-890-10-8%20OPERATOR%20MANUAL%20SINCGARS%20GROUND%20ICOM%20COMBAT%20NET%20RADIOS.pdf#page=112) describes the two sets and CX-13298. The model uses the 15 ft version.
