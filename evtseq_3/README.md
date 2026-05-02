Event sequencer "3" (2-channel version)

(Would be "2025a" under old schema, but let's change it again)

Powers up outputs in pre-defined sequence
Provides servo output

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

Testing notes:
- When button is mounted, programming clip is very hard to use.
  Need to move programming pinout closer to the edge.
- Red LED has 1K resistor... that's really dim! Change to 220.
- This one also have STC8H1K17T ("T" model) with weird pinout
- There is a short bootloader time when outputs are half-on.. need 
  to add pull-ups
- Measured sleep current.. 2.9uA (3xAAA, with nothing attached)





