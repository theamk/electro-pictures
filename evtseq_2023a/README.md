Event sequencer

Powers up outputs in pre-defined sequence

Revision 1
----------

Design from scratch, brand new idea. Using STM8 MCU and JLCPCB assembly.

Fun fact: there is "I2C" connector with .050 pitch, in case we want an I2C
device like a screen.

Ordered prototype 2023-06-04, green PCB
Testing summary:
- Tested basic firmware only (button/EEPROM not tested yet)
- Works fine with LEDs only, but horrible reboot-due-to-noise problem
   - Since button support is not done yet, if you connect device to channel 2,
     there is infinite loop: power up ch1, wait, power up ch2, insta-reboot,
     power up ch1, etc..
   - Scope shown 20-50uS spikes to ~2V
- Tested reboot improvements, using I2C holes
   - 33uF cap - did not help
   - 100uF cap - worked partially, sound was OK from 2nd attempt, motors were not
   - 10 ohm resistor + 22 uF cap - worked great
   - another idea: ideal diode
- Forgot + and -  label on silkscren
- Output connectors too far from each other, I think we can violate courtyard size a bit
- GPIO LED (mode setting)

Revision 2
----------
- Add 33 ohm to power
- Replaced 1uF cap with 22uF + 0.1uF cap
- Added green LED on PD5
- Removed I2C connector, replaced with 2 testpoints
- Moved resitors to 0402 size
- Shrunk the board a bit
- Added "rev2" text at back silkscreen

Ordered: 5x for $34.90

Test results:
- Seems more robust, at least does not reboot when powering servo/speakers
- Size decrease is really tiny, the board is still huge

Ordered: 30x for $71.40



