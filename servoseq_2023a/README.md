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

Revision 2 / 2024 reorder
-------------------------

22uF cap went into "Extended" mode
D1 (C72043, Green LEDs in 0603) out of stock, went to yellow (C72038)

Order quote: $103.99 for 50x (blue, lead-free)
including $27.23 PCBs, $76.76 assembly:
 $20.49 in components, $4.91 SMT assembly, $17.60 "feeders loading"
shipping $58 (UPS Express Saver)

Order quote: $37.91 for 30x (blue, lead-free)
including $7.23 PCBs, $30.68 assembly:
 $12.19 in components, $2.82 SMT assembly, $5.74 "extended component fee"

Revision 2 / 2025-06 reorder
-------------------------
D1 (C72043, Green LEDs in 0603) out of stock, went to yellow (C72038)

Order quote: $45.06 for 30x (blue, lead-free)
including $6.80 PCB, $38.26 assembly
 $13.68 in components, $4,62 SMT assembly, $9 "extended component fee"
+ additional 55% tariff at checkout

