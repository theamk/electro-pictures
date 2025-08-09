Event sequencer "2023b" (2-channel version)

Powers up outputs in pre-defined sequence

Revision 1
----------

Significant simplification of 2023a - instead of MCU, use 74AHC123AD
timer.

This chip has 4uA idle current, which means we can drop entire power control
circuit and all related parts.

This chip has 2 channels, so drop number of outputs to 2.
(original plan was only 1 output, but the I could not find any low-Iq single
channel timers, and leaving second channel unused seems wasteful, so decided
to have 2)

It is also not programmable, so hardcode fixed delays and sequencing. Leave
parallel TH footprints so we can test different things once prototypes arrive.

Order notes:
- 2x4 connector C192300 (BOOMELEC) was out of stock, used C5160778 (DEALON) instead
- Had to manually disable POS flag in JLCPCB generator interface on no-populate items
  to avoid "repeated coordinate" error

Ordered: $35.02 for 5x (green, lead-free)
almost half is from 5x "enhanced" parts

Check results:
- default mode (both channels at once) works, gets ~2uA idle current
- chained mode does not work, forgot caaps

Measuring duration:
- Unit 1: 4.16s/8.57s on battery; 4.03s/8.25s @ 5V, 4.45s/9.08-9.11s @ 3.3V
- Unit 2: 4.25-4.29s/8.70-8.76s on battery; 4.48-4.51/8.93-9.15s @ 3.3V
- Unit 3: 5.05-5.31s/10.1-10.5s on battery; 5.13-5.34s/10.40-10.49s @ 3.3V

Revision 2
----------

Fixed chained mode with RC circuit
Made chained mode the default

Ordered: $54.13 for 30x (green, lead-free)

Testing notes:
- It's annoying that thing is activated on power-on. Can we fix this?
- Re-trigger is possible in chained mode - A can be activated while B is active

Ideas for next revision:
- make all connectors align on 0.1" grid, to allow easy test rig making
- make it white, so we have white PCBs (this makes it expensive)
- switch LEDs to 0805, they seem more common

Revision 2, 2025-06 reorder
---------------------------
D5 (C72043, Green LED in 0603) was out of stock, chose C2286 "Red 0603 LED"

Price quote for 30x (green, lead-free): $64.66 for 30x
including $8.60 PCB, $56.66 assembly
 $22.95 in components, $4.52 SMT assembly, $18 "extended component fee"
+ additional 55% tariff at checkout

(+$15.72 shipping Global Standard, 8-13 business days)

order got cancelled due to techinical error. Re-order gave new prices:
Price quote for 30x (green, lead-free): $68.09 for 30x
including $8.00 PCB, $60.09 assembly
 $25.21 in components, $5.69 SMT assembly, $18 "extended component fee"

  
-------
Bigger change:
- Possibly re-do using Schmidt-trigger NAND/flip-flop
  - Nexperia 74AHC123AD datasheet shows it's used on input anyway, so there is no precision loss
  - This should help with "do not activate on power on", and to disable retrigger
- Possibly re-do using low-power comparator + discretes
  - CD14538 datasheet shows divider activated by output pin - this way Iq is very low when device is
    off
- Possibly add potentiometer for delay settings
  - Can we set up things so ch1 and ch2 are both affected at the same time?
  - Or maybe create all-new "1-channel" timer for this? Can use 8-pin part then for smaller size..x








