---
title: "FM Headset"
github: "https://github.com/someonelse20/fm-headset"
description: "A pair of headphones with a built in FM/AM radio and a rechargeable battery."
created_at: "2026-12-5"
total_time: "5h"
---

# December 5, 2026: Drafted schematic

This first journal will be a lot more dense than most because I did a lot of work at once last night. I'll try to keep it as detailed as possible.

## About the project

My friend and I were joking about how pointless a headset that can only listen to the radio would be nowadays. Then I had the though that I can just make one. It's so niche I love the idea and it will be a great way to learn how to make a radeo. I don't have a specific headset picked out yet, I will try to find an old one nobody needs anymore first. Then I just need a FM receiver, a microcontroller, and a way to power it. I remembered seeing a previous hackclub program, [Static](https://static.hackclub.com/), which has a guide on how to make an FM receiver.

## Schematic

Again, I did almost all of the schematic at once so I will split it up into a bunch of different parts.

### USB-C

The MCU I'm using doesn't support USB data and I don't really need it anyways so I'm only using it for power.

![USB-C circuit](images/usb-schematic-1.png)

### Battery charger

The headset needs a battery so I decided to go the full distance and have a rechargeable 18650 because I have a few lying around. For the charger IC first considered something like the MCP73811T because it's cheaper but decided on the BQ21040DBV because I have used it successfully before, has the same package, and has more features. I hooked it up according to the datasheet. The datasheet calls for a thermistor next to the battery, but I plan on having the circuitry on one side of the headphones, and the battery on the other. I will probably end up hooking up a thermistor to external wires and running it along the battery.

![Battery charger circuit](images/bat-charger-schematic-1.png)

### Buck-boost regulator

For the regulator I chose to use a buck-boost one so it can still run at 3.3v when the battery is low at 3.0v. I went to TI's webench power designer and found a circuit for the TPS63000 which is in stock at digikey and has a kicad symbol with plenty of input voltage range. I hooked it up according to webench's design.

![Regulator circuit](images/reg-schematic-1.png)

### Microcontroller

For the microcontroller I asked my ai what I should do and it recommended the STM32F030F4P6. I checked it out and it has a footprint that is easy to solder and is very cheap. I really don't need much compute so a lower end MCU like this is fine. I opened up stm32cubemx and made a pinout. It's not complete yet but I have I2C as a bare minimum to control the FM receiver. I also added an ADC channel to measure the battery voltage.

![STM32CubeMX pinout](images/mcu-pinout-1.png)

I labeled the pins I need so far and added the decoupling cap, oscillator, and voltage dividor to keep the ADC under 3.3v.

![MCU circuit](images/mcu-schematic-1.png)

### FM receiver

The hackclub static guide I used for reference used the RDA5807 module. I couldn't find the individual IC anywhere, I could only find modules for it. I started designing around it and even made a custom symbol.

![RDA5807 symbol](images/RDA5807-symbol-1.png)

I didn't like that I couldn't find the IC and started looking for a replacement. I found the Si4730-D60-GU on digikey and it was pretty much the only chip that would work that was still in stock for a reasonable price. I originally started designing with the SI4704-D60-GU but swiched over to the Si4730-D60-GU because kicad has a symbol for it and it has more features. With the new chip I could also seek channels and receive AM as well as FM. It also support digital audio out but I don't need that so I left those pins unconnected. Currently the AM pins are also unconnected but after looking at the application notes it's only three extra components so I will add that in later because I can and why not. For the FM anetnna I'm using a 3.5mm jack like the static guide.

![FM receiver circuit](images/fm-receiver-schematic-1.png)

### Amplifier

Strictly speaking, I probably don't need an amplifier and can just connect to the headphones' audio input but I though it would be more interesting to entirely replace the electronics. Like the FM receiver, the amplifier used in the static guide is also discontinued and I had to find a replacement. From what I could find most amplifier ICs are designed to work with 5v and there aren't too many I could find for 3.3v. I did find the LM4811 which looks like it could work but I was a bit concerned that it wouldn't have enough output power. After doing a little more research I think it should be enough because I'm only using it for headphones, not a large speaker. The LM4811 has digital volume control but it looks very complicated to control and program for as it needs a clock signal with pulses to increase and decrease the volume one step at a time. So I went back to the static schematic for reference to control the volume but I was confused about the potentiometer until I learned about dual/stereo potentiometers. I left a note so I wouldn't be confused looking back at the schematic. I will still probably hook up the digital volume control just in case though.

![Amplifier circuit](images/amp-schematic-1.png)

**Total time spent: 5h**

# December 5, 2026: Added AM antenna

There is only a few more parts to add an AM antenna so I did. I added the series capacitor and parallel inductor according to the application note. I couldn't find the ferrite lop AM antenna the documentation called for though. I did find some guides to make one myself but I would need to tune it which I don't have the tools for. For now I will keep the parts on the schematic and will probably just leave the AM antenna unconnected until I can find or make one.

![Antennas circuit](images/antennas-schematic-1.png)

**Total time spent: 1h**

# December 9, 2026: Wrote FM chip driver

I couldn't find an extra headset I could use so I had the idea to take a pair of headphones that don't have speakers or anything and add them in myself. I haven't found or bought one yet so in the meantime I wrote the driver for the FM receiver. I couldn't find someone else's driver that I could use easily so I decided to write my own. The datasheet pointed to an application note for how to program it. I have written drivers before so it wasn't all new to me. To simplify things I didn't include functions to change the settings as all I need is basic FM receiving. I also made it so the actual hardware functions are defined externally so it could be used for other platforms other than STM32.

![Programming guide](images/fm-prog-datasheet-1.png)

**Total time spent: 2h**

# December 12, 2026: Designed PCB layout

I still haven't found a pair of headphones to use and I got tired of waiting and just started designing the PCB anyway making it as small as I could. I started by finishing up the schematic by adding buttons to change the frequency. I decided to not include pull down resistors as the STM32 can do that without external components.

![Button circuit](images/btn-schematic-1.png)

I then added footprints for everything. Kicad doesn't have a footprint for the 3.5mm audio jack so I downloaded one from digikey. I went back and fourth on weather I should mount the volume potentiometer directly on the board or externally on wires. Since the audio would be running through the potentiometer, the shorter the connection the better. But if I mounted the potentiometer on the board they would be in an awkward position to change the volume. I decided to keep my original design and mount the potentiometer externally with a few short wires. I put all the footprints into the PCB editor and started designing the layout. I decided to just go for it and I did the whole layout at a time. I put the FM receiver and the amplifier at the top of the board and the power and MCU at the bottom. I think I'll try to have separate ground planes to help get a clean ground. I noticed that once I did the layout, the headers for the left speaker was on the right of the PCB and the one for the right was on the left. I left a note in the schematic and I will probably switch this around to avoid confusion. I also made sure to place the charging LED close to the USB port so that it could be seen when the housing is on. I also noticed that the USB port is different because I used the power only port in the schematic. If I can't find a part with this footprint, I'll switch it over. I think I'll also remove the MCU's oscillator because it's not needed.

![Initial PCB layout](images/PCB-layout-1.png)

**Total time spent: 3h**

# December 21, 2026: Started CAD

While I was at wallmart I picked up a pair of cheap headphones.

![Headphones Unboxed](images/headset_unbox.jpg)

I took them all apart to see how it works. There wasn't a circuit board in them, only a direct soldered connection from the speakers to the cable which I desoldered.

![Headphones disassembled](images/headset_disassembled.jpg)

I then took my calipers and modeled the cup on them. I probably didn't need to do this as I will need to make my own to fit the circuit but it was good to get a reference anyways.

![Stock cup model](images/stock-cup-model-1.png)

Next I designed the mating part between the cup and the upper frame. This I did need for my design and took a bit to get right. It is very small and needs a lot of specific features for it to mate correctly. I 3d prined about a dozen prototypes before I got it right but it fits pretty good now.

![Upper hinge model](images/upper-hinge-model-1.png)

![Upper hinge prototype](images/upper-hinge-prototype-1.jpg)

**Total time spent: 4h**

# December 27, 2026: Designed shell

Once I got a hinge design that worked, I started to design the shell to house the electronics. I already modeled the shell that the headphones came with so I used that as a base. I made it more of an egg shape rather than a circle so it can fit an 18650 battery to power it. I added standoffs so the speakers can be screwed to it. I printed it and it fit the speakers but I didn't like the gap it had that the speaker didn't cover.

![Shell prototype 1](images/shell-prototype-1.jpg)

For the next design I added a face to cover what the speaker didn't. This made it tricky to print with supports and hard to fit the battery.

![Shell prototype 2](images/shell-prototype-2.jpg)

To fix the problems of the previous design I made the cover a separate part and added a mounting hole. I also added the hinge on to start testing that as well. The mounting hole made the shell a bit shorter and it made it so the battery still wouldn't fit. The edges of the cover also sagged without support.

![Shell prototype 3](images/shell-prototype-3.jpg)

I made the whole shell a bit longer and added supporting columns for the cover. I was able to mount this nicely to the frame and it moved well exept that the hinge was on backwards and the speaker was facing the wrong way.

![Shell prototype 4](images/shell-prototype-4.jpg)

I flipped the hinge around in the model but I stopped there for now as I want to add in button and potentiometer mounts to the model.

![Shell model](images/shell-model-1.png)

**Total time spent: 3h**

# December 27, 2026: Redesigned PCB layout

I went back and redesigned the PCB layout to fit the shell I modeled. To make sure it fit I started by sketching out a circle that would fit in the shell. Then I made an octogon inside the circle so I would have straight edges to place pin headers on. I then placed the external connections, rotating some 45 degrees as needed. I then moved the sections from the old layout to the new. I actually have a little more room with the new layout so I tried my best to create more space between the analog audio and digital circuits. I also changed the footprint of the AM antenna headers from 2mm to 1mm so it could fit better. I also moved the crystal for the mcu so it could fit better as well.

![New PCB layout](images/PCB-layout-2.png)

**Total time spent: 1h**

# December 27, 2026: Got PCB to mount with shell

I exported the new PCB layout and put it into the cad file but I quickly found out it wouldn't fit.

![Shell interference](images/shell-model-2.png)

So I went into kicad and clipped the offending edges and got it to fit.

![Clipped layout](images/PCB-3d-1.png)

![PCB fitting into shell](images/shell-model-3.png)

Next I created holes for the antenna 3.5mm jack and the USB port.

![Antenna jack port](images/ant-jack-model-1.png)

![USB port](images/usb-model-1.png)

For the controls I decided to use two large-ish buttons I have laying around and a power switch. I also decided to add a 4 digit 7 segment display to show the current radio station. I found a display I already have and I'll add the electronics for it next.

![Interface](images/interface-model-1.png)

**Total time spent: 1h**

# December 27, 2026: Added 7 segment circuit

When I went to add the circuit to drive the 7 segment display I imedietly ran into the problem of how to drive it. The MCU was pretty much out of GPIOs so I couldn't drive it from that. I remembered that along with the display I must of had a chip to drive it, which I found and was a SN74HC59N. I looked up the datasheet and was very confused on what exactly it was and how to drive it. It also was in a large package that would have taken up a lot of space. I then looked into an I/O expander IC. In the middle of this I still wasn't sure how I would actually drive it until I learned that it was multiplexed and I would need to flash each digit in a sequence. I also considered using a larger expander IC or even a separate MCU. I eventually settled on using a single I/O expander and using what GPIOs I had left. I also removed the digital volume controls and crystal oscillator to free up some more GPIOs and wired up the radio module's reset pin to the mcu. I then added the power switch into the schematic.

![Display circuit](images/display-schematic-1.png)

I put all the footprints into the PCB layout and since it was just resistors and an IC it didn't take too long.

![Display PCB layout](images/display-layout-1.png)

I also reorganized the schematic so it would all fit on the page.

![Reorganized schematic](images/full-schematic-1.png)

**Total time spent: 3h**

# December 27, 2026: Added wiring holes to model

While working on the PCB I remembered that I forgot to add wiring holes to the model. This didn't take me long as it's just two holes.

![Wiring holes](images/shell-model-4.png)

**Total time spent: 0.5h**

# December 29, 2026: Added battery protection circuit

I though I was pretty much done with the schematic but I had the idea of giving it to an ai to review it. So I exported a pdf and gave it to claude. It was pretty good and it pointed out some errors I missed. Most importantly, the I2C nets were misslabled and they didn't have pullups, RF_GND didn't connect to ground, and I didn't have a battery protection circuit. Most of them were quick fixes but I went looking for a battery protection IC and found the BQ297000DSER. I wired that up with a dual mosfet I found that techically has too much resistance causing the overcurrent protection to trip at a lower current, but the whole circuit draws so little power it should be fine. I also added a p mosfet for reverse polarity protection. I added a crystal oscillator to the radio IC because I wasn't sure it needed it. For the display, I moved the resistors from the high side to the low side to ensure that each LED had its own limiting resistor. I also changed the value from 150 to 470 ohms.

![Updated Schematic](images/full-schematic-2.png)

Here is the updated PCB layout as well. I adjusted the position of the power circuits to fit a little better and add the battery protection stuff. I also added the resistors around the I/O expander.

![Updated PCB layout](images/PCB-layout-3.png)

**Total time spent: 2h**

# December 30, 2026: Routed PCB 

Since the layout was ready, I started routing the PCB. I started with the power routing. I used nice wide traces for the battery and 3.3v lines. Next, I routed the digital traces for the MCU and the I/O expander. The traces from the MCU and the display all had to go through the bottom layer but I kept them together. Below the MCU was pretty crouded but I managed to fit it all with two layers. Then I routed the audio traces. I tried to keep good separation for the audio circuits and I used a slightly larger trace width of 0.3mm. Once I was done routing I added a ground fill on each layer and added lots of ground vias, especially around the radio and audio components. I ran the DRC and fixed what I missed. Since it worked well for the schematic. I gave the file to claude. It pointed out a few things I forgot to connect and it recommended that I add decoupling capacitors for the I/O expander and add two 0 ohm to set the regulator power mode. For the I/O expander, the datasheet doesn't say it needs decoupling capacitor but it couldn't hurt so I added them in. For the regulator, I added that in as well to see which setting works better.

![Routed PCB](images/full-pcb-1.png)

**Total time spent: 2h**

