Servo sequencer

Controls servos via preset pattern

Revision 1
----------

Design from scratch to replace 2022 version. This time using STM8 and
for JLCPCB assembly.

Fun fact: there is an unpopulated resistor pads with Rx and Tx pins, in case
we ever want GPIO.

Ordered prototype 2023-06-04, green PCB
Testing summary:
 - tested basic firmware only (button/EEPROM not tested yet)
 - works fine: even with old battery, no rebooting problems.

With my cheap micro-PSU, if voltage is less than 4 volts, the device goes
crazy with 

Revision 2
----------
Improved pulse resistance, motivated by evtseq_2023a work.

- Add 220 ohm resistors to signal lines
- Add 10 ohm to power
- Replaced 10uF cap with 22uF + 0.1uF cap
- Added fills around power + servo connectors to prevent delamination from rough handling
- Add "rev2" to silkscreen

Order quote: $43.67 for 30x (blue, lead-free)

Testing notes:
- 3 PCBs were bad - STM8 was mounted with offset of 1 pin


