# Motovola Talkalong FR50

Open [Motovola FR50.blend](Motovola%20FR50.blend) in Blender 5.3.1. The scene opens assembled and powered off. Press **Space** over the viewport for a 25-second inspection at 30 fps. The 16 camera moves have independent cuts. Press **Numpad 0** to leave the camera and orbit the model. Select a part in the Outliner and press **Numpad Period** to frame it. The Blender text block **START HERE** contains the controls and shot list.

## Try the controls

Pause at frame 1. Select **Radio** and expand **Object Properties → Custom Properties**. The sliders add to the demonstration poses, so set them back to zero before playing the timeline. The rig works with automatic Python execution disabled.

| Slider | Part and travel | Frames to inspect |
| --- | --- | --- |
| 01 Power and volume | Turn the cap and spindle clockwise. Zero is off. Set 0.05 to clear the detent and illuminate the blank LCD. | 50, 63, 243, 279 |
| 02 Monitor | Press the left key 0.672 mm. | 80 |
| 03 Call | Press the central key 0.723 mm. | 106 |
| 04 Channel | Press the right key 0.672 mm. | 129 |
| 05 Scroll | Rock the single moulded arrow pad by 4°. Use +1 for up and −1 for down. | 152, 175 |
| 06 Push to talk | Press the orange switch along its inclined seat. The pilot lights when powered. | 206 |
| 07 Lift knob | Pull the cap 17 mm off the keyed spindle. | 314 |
| 08 Lift antenna | Raise the assembly 16 mm. The sleeve and helical element follow. | 314 |
| 09 Lift sleeve | Raise the boot 55 mm to expose the coil. | 378 |

For rear access, release the belt clip (477), pivot the bottom latch (518), then remove the battery door (536). Frame 588 shows the separated parts and 598 shows the three AA bays. The radio is together again at 714.

The Action Editor contains 21 reusable action assets. Each has a `controller` property naming its target. In a working copy, unlink that part's `Inspection` action at frame 1 before assigning an individual action. The origins are the physical pivots. Reverse actions refit the detachable parts.

## Display and finish

The `LCD` mesh sits behind the independent `Window` and `Fascia`. Its `Surface` UV maps a 19.46 × 13.86 mm rectangle, with U increasing to the right and V increasing upward. The printed aperture is 18.85 × 13.23 mm with a 1.92 mm corner radius. A 1946 × 1386 px canvas gives 100 pixels per millimetre for future artwork. The `FR50 / LCD` material reads the dial angle to switch the backlight. The screen stays blank in both states. The indicator flashes at startup on the inspection timeline. No menu, sound or radio logic is included.

Use Cycles to inspect the refractive polycarbonate cover. Material Preview and EEVEE use a transparent cover with a Fresnel reflection. The 43 packed images include physically scaled colour, roughness and tangent-space normal maps, plus printing and wear masks. `Surface` registers those masks. `Finish` repeats the material grain every 25.6 mm. Normals use +Y. The split-V emblem and italic Motovola lettering follow the V60 identity. Talkalong, the serials and the barcodes are fictional.

## Scale and references

The model uses metres, displays millimetres and faces −Y with Z up. Its feet rest at Z = 0. The installed tip is 165.09 mm above the floor. Overall width and depth including the projecting controls and belt clip are 59.33 mm and 41.91 mm. [WirelessPro's FR50 dimensions](https://www.wirelesspro.com/motorolafr505.html?viewfullsite=1) give a nominal 165.1 mm height with the antenna and a 57.4 × 33.0 mm case.

- [Motorola's FR50/FR60 guide, pages 3–4](https://www.richardhess.com/manuals/Motorola_Talkabout_FRS_Walkie_Talkie_FR50_FR60_English.pdf#page=3) informed the FR50 controls, power indication, battery polarity, clip and latch motions.
- [Photos of the same slate radio](https://www.ebay.com/itm/305214481603) guided the silhouette, front controls, left grip and back. The camera named `FR50 / Reference` matches the supplied square photograph. Use a square render for this camera.
- [Open battery bay and underside](https://www.ebay.com/itm/306932342105), [rear without the clip](https://www.ebay.com/itm/227524550727) and [exposed antenna](https://www.ebay.com/itm/146348344727) supplied additional angles for the contacts, rails and winding.
- [RigPix](https://www.rigpix.com/licensefree/motorola_fr50.htm) lists a fixed antenna on the production radio. The detachable seat is a custom adaptation. Concealed fittings, fillets, wear and key travel are estimated from photographs.

This high-detail Blender source contains 29 meshes and 630,084 triangles. Readback checks covered packed textures, normals, manifold edges, triangle and UV areas, control travel and moving-part clearance across 754 frames. Some fixed inserts overlap behind the visible surfaces. This asset is for visual use and animation. It excludes internal electronics, fitted cells, game logic and runtime LODs.
