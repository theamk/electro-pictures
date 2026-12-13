power board v3

Goals:
- Single PCB with batteries, switch and outputs. No separate battery box.
- Low overall cost

Baseline: previous option (power2)
- Battery: 3x $0.22
- Battery box with switch: $0.74 (incl shipping, tax)
- JST pinheader: $0.01
- polyfuse 16V 1.5A: $0.07
- output connector 2x5: $0.07
- total parts: $1.55

Option 1: 3x AAA batteries
- Battery: 3x $0.22
- Battery holder: PC-mount 3xAAA
  - https://www.alibaba.com/product-detail/4-5V-AAA-3-Slot-Plastic_1600289528267.html , $0.37 + shipping
  - or BH-AAA-A1AJ024 / C5290193, $0.27
- polyfuse + output connector: $0.15
- switch: SS-12D10 (large slide) $0.17/ea, 8.5mm on/off button $0.19/ea
- Total parts: $1.27
- Downside: through-hole mounting; unswitched battery contacts stick out

Option 2: 1x AAA + boost
- Battery: 1x $0.22
- Battery holder:
  - 3-sided clip: Keystone 55, SMD, C5905849, 2x $0.53/ea but out of stock
     - or: THT MYOUNG MY-AA-07 C2979180, 2x $0.34/ea
     - or: SMD MYOUNG MY-AAA-20-J C6937107, 2x $0.15/ea
  - 1-sided clip (needs 3d printed retention): Keystone 56TR, C238141, 2x $0.57/ea but out of stock
  - THT AA contacts (needs 3d printed retention): Keystone 5201/C238135 spring ($0.22), Keystone 5223/C238137 plain ($0.15) 
  - THT springed contacts: 2x  MYOUNG MY-AAA-12-J C5371799 $0.21
  - 1-cell holder (gold, much shiny): BH-AAA-B5BA021, SMD, C7525446, $0.96/ea
  - 1-cell holder (basic): 	BH-AAA-A1AJ001, THT, C5290189, $0.34/ea
- DC/DC converters, with <1V input
   - Common pinout: 3-pin: 1-GND/2-LX/3-VOUT; 5-pin: 1-EN/2-VOUT/3-NC/4-GND/5-LX
   - HT7750SA (C192571, 200mA, $0.27 but out of stock)     - 
  -  - 500KHz PFM, no diode, 2x 10uF Cap ($0.02, 0805, C15850) + 10uH L ($0.04, 1206, C1051), 5uA Iq, 100mA out
   - MS2304L50T: 370KHz PFM, no diode, 10uF + 100uF caps, 22uH L, 15uA Iq, 50mA out
   - MS2188C50MSGL: same as MS2304
   - XT1861B502SR: 300KHz PFM, no diode, 10uF + 22uF caps, 10uH L, 15uA Iq, 100mA out
   - QX2303L50T: 300KHz PFM, needs diode, 47uF + 100uF caps, 47uH L, 100mA out
   - MHX4004: charge pump, needs at least 2.2V in
   - MD88R50: needs diode, 100mA out
   - ETA1036: no diode, 4.7uF + 22uF + 2.2nF cap, 2.2uH L, short-circuit protection, 300mA out, 40uA Iq
     - $0.19, C7435196
     - Winner! (because of short-circuit protection and high Iout)
   - ETA1039: 1.5A out, but needs 1.8V at least
   
Option 3: CR2450 + boost
- Battery: 1x $0.43
- Holder: 
   - BT-M-G0-R-CR2450C / C52748069 - $0.14 (SMD)
   - BS-24-B4AK023 / C2902329 - $0.20 (but only 1 in stock)
   - Keystone 3009 / C238101 - $0.76 (THT metal shell)
- Maybe same HT7750SA DC/DC converter (or can do MT3608, which is cheaper but needs more parts)
- 
- 
  
