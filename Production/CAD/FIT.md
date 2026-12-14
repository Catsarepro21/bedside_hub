# Bedside Hub enclosure fit

Print the five STL files in millimetres at 100% scale. The faceplate and shell are a matched revision. The knob, speaker cup and spacer are unchanged. The existing STEP and KiCad component models still show the previous mounting arrangement.

## Before soldering

- J3 and J4 have 8.05 mm nominal space from the front PCB surface to the pocket floor. Keep the entire installed stack at or below 7.5 mm including pins, components and solder. The 8 mm standoffs shown in the models are too tall. Use short soldered pins or flexible wires. Use wires for the speaker instead of a tall terminal block. Check clearance on both sides of the breakouts.
- The 2.5 mm mic opening targets the J4 footprint mark at board X 116.58, Y 105.29. Check the actual microphone port against the opening. If it differs, wire the board by signal and position its acoustic port at the hole. Leave the port open.
- J6 uses individual flexible wires for the display. Keep the height including bends and clipped F1 leads within 6.5 mm above the PCB outside the pockets. Check the display against the 41.4 by 31.6 mm window and 56 by 31.7 mm mounting pattern. Match pin labels individually.
- X1 uses a slim USB-C cable. Test the cable through the upper notch with the board screwed in before fixing the breakout height. The notch is 17.6 mm wide. Keep the plug body clear of the PCB edge.
- The 58 by 19.9 mm shared opening fits the modeled MX cap outlines. Check full travel with the real caps.
- Verify the rear J2 pin orientation and net order against the actual radio, and dry-fit the spring antenna before closing the shell.

## Checks

Both revised meshes have paired edges with consistent winding, no zero-area triangles and no nonadjacent triangle intersections flagged by Blender. The shell inner lip was corrected where it crossed the roof. Sampled USB cable paths, keycap outlines, pocket corners and mic center passed using the nominal PCB bosses and estimated shell alignment. No physical print or complete assembly test has been performed.

## Rev 3R

- Viewed from the rear with the ESP32 antenna at the top, J2 reads left to right from the bottom row upward as GND / 3V3, GDO0 / CSN, SCK / MOSI, MISO / NC. The square pad is ground. The E07-M1101D-TH layout assumes pins opposite the component side. Match the actual module labels and confirm ground and supply continuity with power off. The STEP shows the socket only. Dry-fit the spring antenna.
- Solder the three strip leads directly into J5 from the back. Pad 1 (rounded rectangle) goes to +5 V, pad 2 to strip DIN and pad 3 to ground. Secure insulated leads to the enclosure for strain relief. The 0.90 mm holes replace the vertical connector.
- The STEP still uses nominal tall J3, J4 and J6 models. Follow the low-profile mounting dimensions above.
