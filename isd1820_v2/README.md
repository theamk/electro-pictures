Sound recorder board for ISD1820 chip

Accepts a pre-recorded sound recorder chip (ISD1820) and plays sounds, once or looped.
A separate device records the sounds.

Revision 0 (not assembled)
----------

Modified 2022 version to incorporate speaker mount, testing the
hole cutting capabilities and idea of mounting speaker directly to board.

Testing notes:
- Holes could be a bit closer

Revision 1
----------

- Converted all parts to SMD
  - sadly except socket, they had no DIP-14 SMD sockets in stock.
- Added real loop/once switch
- Added second set of pads inside the PCB to mount speaker more rigidly

Testing notes:
- Works pretty well!
- Soldering speaker takes a while. Could increase hole diameter a bit so it's easier.

Revision 2
----------
- Increased hole size from 1.0 to 1.5 mm
- Added fills around power connector to prevent delamination from rough handling
- Added "rev2" to silkscreen
- Corrected rotation of DIP socket

Thought about removing outer set of speaker pads, decided it's OK.

Order quote: $56.99 for 50x (black, lead-free)

Test result: seem to work

Note for revision 3:
- Maybe move pin holes a bit further for speaker hole
- Or more extreme: make speaker pads longer, add multiple set of holes
  to accomodate various sizes of speakers
- Increase speaker diameter

Speaker selection:
- Was designed for aliexpress speaker
  magnet diameter: 15.8mm
  contact spacing: 7 - 13.8mm
- ebay https://www.ebay.com/itm/144996352943 (seller dgkunkungy10, $13.59/20)
  "20mm-50mm 0.5W 8 ohm Inside Magnet Loudspeaker Electronic Speaker for Arduino Pi"
  magnet diameter: 17.3mm - does not fit in PCB
  contact spacing: 10.1 - 14.7mm
  
  

  


