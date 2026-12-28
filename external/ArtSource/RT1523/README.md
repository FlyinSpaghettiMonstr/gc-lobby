# Motovola Talkalong RT-1523F

Open [Motovola RT-1523F.blend](Motovola%20RT-1523F.blend) in Blender 5.3.1. Press Space for the 655-frame inspection at 30 fps. Use Cycles for the printed legends, paint grain and blank LCD backlight. Solid shading shows the moving geometry. All label images are packed.

## Inspect the mechanism

Pause at frame 1 and select **Radio** in the Outliner. Open Object Properties → Custom Properties. The sliders run from 0 to 1 and combine with the **Inspection** animation by taking the higher value. Reset them to zero before playback.

| Frames | Control | Motion |
| --- | --- | --- |
| 20–32, 204–216 | Power | Selector rotates and the blank backlight switches at the detent. |
| 38–197 | Key … | Sixteen independent 1.05 mm presses, left to right, top to bottom. Each legend travels with its key. |
| 224–289 | Remove knob | Pull the cap 33 mm off the spindle and refit it. |
| 292–411 | Fit antenna | Approach, twist into the RF socket, release and withdraw. |
| 325–380 | Upright | Rotate the receiver 90° for manpack carry. See the full whip at 349 and the face at 355. |
| 417–480, 581–643 | Mount | Insert the same receiver into the fixed vehicle tray or pull it free. |
| 481–498, 565–579 | Latch | Swing the retaining bar after seating or before withdrawal. |
| 499–507, 531–545 | Breaker, Rocker | Press the adapter control and rock the switch. |

For a manpack pose set **Fit antenna** and **Upright** to 1. For vehicle use set both back to zero, then set **Mount** and **Latch** to 1. Zero on Mount or Fit antenna stows that accessory at zero scale. Use 0.001 for the fully withdrawn visible pose. These are independent art controls without mechanical interlocks.

The Action Editor has 30 reusable action assets for **Radio**. In a working copy, clear the action from **Inspection** at frame 1, then assign a clip to **Radio**. Leave the other sliders in the desired starting pose. The main sequence uses camera markers. Clear those markers for a fixed view.

## Geometry and scope

The scene uses millimetres with a 0.001 metre unit scale. The front faces −Y with Z up. The LCD mesh has a **Surface** UV for a 49.5 × 14.4 mm blank, with a smaller rounded visible aperture. Its material is **LCD • backlight**. Add artwork there later. No display content or radio simulation is included.

The supplied catalogue view and the Army ASIP drawing set the exterior target. The split-V and italic Motovola mark come from the project's FR50 artwork following the V60 identity. Talkalong and the plate data are fictional. The shell follows the nominal 135 × 256 × 87 mm envelope. The manpack uses the internal-battery layout and a 1,049 mm short whip. The vehicle model represents a single-radio adapter with a nominal 236 × 285 × 190 mm envelope.

This is an articulated Blender source asset. The rear interface, fasteners, hidden joints, control travel, whip fitting, rack depth details and latch motion are visual estimates. The removable selector cap is an art feature. Textile carrier, handset, vehicle cabling, external vehicle antenna, battery internals and engine integration are outside this model.

## Reference notes

- [FM 6-02.72, figure I-5](https://www.militarynewbie.com/manuals/pdfs/FM-6-02.72-Tactical-Radios.pdf#page=15) shows the compact E panel, keypad layout and connector locations.
- [TM 11-5820-890-10-8, receiver dimensions](https://www.liberatedmanuals.com/TM-11-5820-890-10-8.pdf#page=35), [single ASIP mount, figure 2-24](https://www.liberatedmanuals.com/TM-11-5820-890-10-8.pdf#page=63) and [internal battery note](https://www.liberatedmanuals.com/TM-11-5820-890-10-8.pdf#page=330) informed scale and configurations.
- [RT-1523E photographs](https://www.ebay.com/itm/287000172783) informed the shoulder cutouts, selector paddle, data plate, fasteners and connector finish. E and F share the front layout. The F designation is a modeling choice.

