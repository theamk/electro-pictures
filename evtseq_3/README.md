# Event sequencer "3" (2-channel version)

(Would be "2025a" under old schema, but that turned out to be awkward, so let's change it again)

A hybrid device:
- Powers up outputs in pre-defined sequence
- Provides servo outputs

Connection:
- Use BATT connector for battery input (3xAA/AAA, fused with polyfuse)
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
Update on 2023b - instead of 74AHC123AD timer, go back to MCU.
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
- Red LED has 1K resistor... that's pretty dim! Change to 220.
- This one also have STC8H1K17T ("T" model) with weird pinout
- There is a short bootloader time when outputs are half-on.. need
  to add pull-ups
- Measured sleep current.. 2.9uA (3xAAA, with nothing attached). Nice!
- Change servo labels to wire color
- Maybe add 1K-10K resistor across outputs, so one can use as logic output






