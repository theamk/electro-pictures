# Event sequencer "3" (2-channel version)

(Would be "evtseq_2025a" under old schema, but that turned out to be awkward, so lets change it again)

A hybrid device:
- Powers up outputs in pre-defined sequence
- Provides servo outputs

Connection:
- Use BATT connector for battery input (3xAA/AAA, fused with 1.5A polyfuse)
- Use ALWAYS connector to power other devices, or for un-fused input
- CH1 is power on/off output for LEDs, speaker, etc..
- CH2/SERVO is hybrid output
    - Use + and - as dual power on/off output (and ignore servo)
    - Or plug up to 2 servos

Setup:
- Press SETUP button to enter setup mode
- The light starts to blink "repeats" value, then waits for a bit, then starts again:
    - 1 blink:  repeat 1 time
    - 2 blinks: repeat 2 times
    - 3 blinks: repeat 5 times
    - 4 blinks: repeat 10 times
- Press SETUP button again to cycle to next value
- Press "START" or wait for 10 seconds to save settings and exit setup mode
- (Not implemented yet) Hold SETUP button for 1 second to switch program

Program 1:
- Cycle time of 1.5 seconds
- CH1: Powered up while the servo is working + same time afterwards (1.5 sec * 2 * cycle)
- CH2/SERVO:
   - Powered up for (1.5 sec * cycle)
   - Servo A is 0.5 sec slow move CW / 0.25 sec hold / 0.5 sec slow move CCW / 0.25 sec hold
   - Servo B is jump CCW / 0.25 sec hold / jump CW / 0.75 sec hold / jump back CCW / 0.5 sec hold
- Restart after end of cycle if START is pressed again

Revision 1
----------
Update on evtseq_2023b - instead of 74AHC123AD timer, go back to MCU.
This time STC8 series, so it can actually sleep properly (a random
test showed 0.4uA).

This makes schematics less complex, allows changing delay time,
and allows add servo "for free" too. The servo is power-switched,
so it is possible to use it's power rail with regular devices as well.


Order notes 2025-10-11:
- ordered 5x, prototype.
- did not mount 0.100 connectors to save cost
- $27.52 total (green, lead-free)
  - $3.10 PCB, $24.42 assembly: $9.00 extended part fee (3x), $4.54 parts
- Final price: $23.18 (+$3.30 shipping, +$1.36 tax, -$9.00 SMT coupon)

Testing notes / to fix.
- When button is mounted, programming clip is very hard to use.
  Need to move programming pinout closer to the edge.
- Measured sleep current.. 2.9uA (3xAAA, with nothing attached). Nice!
- Red LED has 1K resistor... that's pretty dim! Decrease it?
  - Turns out, this was low duty cycle or something, seems fine now
- This one also have STC8H1K17T ("T" model) with weird pinout
- There is a short bootloader time when outputs are half-on.. need
  to add pull-ups
- Maybe add 1K-10K resistor across outputs, so power outputs have logic level
- Change servo labels to wire colors (RED/BROWN/YELLOW)
- Should we get at least partial hole/button compatibility with evtseq_2023b?
   - evtseq_2023b board size: 63.754x18.669mm, with holes 2mm from edge
      - Button (rel to edge): X=28.70/35.05mm, Y=9.61/9.05mm (slightly off-center)
      - Button (rel to hole): X=22.70/33.05mm, Y=7.61/7.05mm (slightly off-center)
   - This design board size: 55.88mmx20.32mm (2200x800 mil), with holes 2.54mm from edge
      - Button (rel to edge): X=31.132/24.748mm (1225.7/974.33 mil), Y=10.160/10.160mm (centered)
      - Button (rel to hole): X=28.592/22.208mm, Y=7.62/7.62mm (centered)
   - maybe not..  centered is better.. but at least button X position shoud be round, in mil or in mm
   - Reason: footprint for button ("Button_Switch_THT:SW_PUSH-12mm") is non-symmetric
      - Circle center is (250, 100) mil
      - Pads are in square (0, 0)-(492.12598, 196.85039)mil (0,0)-(12.5,5)mm
      - Error is (3.937009, 1.574805) mil
      - Maybe re-do the footprint with origin at center?
- If space permits, maybe add testpoints?
- Add pours around connectors, for more mechanical stability

Revision 2
----------
Updated:
- Added 10K across outputs, to make sure output goes all the way to 0 when off
- Added 10K FET gate pull-up, to ensure things are off at startup
- Changed STC8H1K17T-33I-TSSOP20 (C20416479, $0.218)
  to STC8H1K17-36I-TSSOP20 (C915675, $0.38). Not sure why those are more
  expensive, but they have much higher stock.
  - Will pre-order 50x to get lower price
- Moved progamming connector closer to edge of board
- Added pours around connectors, for mechanical stability
- Added two testpoints for future extensibility
- Added BROWN/RED/ORANGE labels around servo connector
- No changes in PCB size or button placement
- Updated SOT-23 footprint CPL rotation: -90 -> 180

Order notes 2026-05-10
- almost ordered 30x
- $67.61 total (blue, lead-free)
  - $8.00 PCB, $59.61 assembly: $18.24 extended part fee (6x), $21.10 parts
- Final price: $134.01 (+44.34 DHL shipping, +$24.01 customs duties, -$9.00 SMT coupon, $7.06 sales tax)
  - Mentions $9.99 "prepaid amount" (parts from the library)
  - will combine shipping

Order notes 2026-09-25
- $71.45 total (30x blue, lead-free)
   - $8.60 PCB, $62.85 assembly; $18.54 extended part fee (6x), $26.77 parts
- Final price: $134.91 (+32.99 DHL shipping, +$32.88 customs duties, -$9.00 SMT coupon, $6.59 sales tax)
  - Mentions $9.99 "prepaid amount" (parts from the library)

