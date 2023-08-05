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

Revision 2
----------

Fixed chained mode with RC circuit
Made chained mode the default

Ordered: $54.13 for 30x (green, lead-free)







