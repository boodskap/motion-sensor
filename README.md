# Motion Sensor

A battery motion sensor for a room, hall or staircase that you can print and build yourself. It tells you when somebody moves, and when it has been quiet again for a while.

| Ready to hang | Battery pack tipped out to charge |
|---|---|
| ![The sensor with its white dome beside the battery pack](docs/images/motion_sensor.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 75 × 24 mm, and the dome stands out about 5 mm more.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Tells you when somebody moves,** normally within a few seconds.
- **Tells you when it is quiet again,** five minutes after the last movement at first. You can choose from 1 minute to 4 hours.
- **Counts how often motion began,** so a visit is not lost if the receiver was off for a while.
- **Takes no pictures and hears nothing.** It only notices warmth that moves.
- **Should run for 9 to 15 months on one charge.** The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  D[Somebody moves] --> S[Motion sensor]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

> [!CAUTION]
> This is a convenience, not a burglar alarm, and it must not be relied on to notice an intruder or a person in need of help. It can miss somebody, a message can be late or lost, and no message does not mean that all is well.

## How it fits together

![Cutaway of the motion sensor on a wall, with the module looking out through the lid](docs/images/cutaway.png)

![Exploded view of the motion sensor with every printed part, battery and board named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the wires, antenna, spring contacts, screws and small electronic parts are left out. The cutaway leaves out the charger board too.

## Parts and cost

About **₹2,450** for one hand-wired sensor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| AM312 mini infrared motion module ([Robocraze](https://robocraze.com/products/smartelex-am312-pir-motion-sensor)) | 180 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistors 1 kΩ and 100 kΩ | 4 (est.) |
| Electrolytic capacitor 100 µF, 10 V or more, about 5 × 11 mm | 5 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Wall screws with plugs: two 4 mm with a pan head, two 3.5 mm countersunk | 30 (est.) |
| About 70 g of PETG or ASA filament | 80 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!IMPORTANT]
> **Do not use print files from before 25 December 2026, 23:05 India time.** The old pack shell had no proper holes for the cover's screws, its catch was weak, and the case had only two wall screws. Print the case, pack shell and pack cover from this version.

> [!TIP]
> **Print `hole_gauge_print_first.stl` first.** Sellers do not agree on the size of the motion module's dome. Find the hole that it slides through without force. If that is not 12.5 mm, set `dome_hole` in [`lid.part.txt`](hardware/source/lid.part.txt) or widen the lid's hole with a file.
>
> Measure the spring contacts, the charger board and the battery cell too. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. The lid lies on its outer face. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `hole_gauge_print_first.stl` | 1, before the rest |

[`motion_sensor_plate.3mf`](hardware/motion_sensor_plate.3mf) holds all of them together, and [`motion_sensor.step`](hardware/motion_sensor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Motion module + | 3V3 through 1 kΩ |
| Motion module − | GND |
| Motion module OUT | D7 |
| 100 µF capacitor | its + to the module's +, its − to the module's − |
| 100 kΩ | between D7 and GND |

The 1 kΩ and the capacitor keep the radio's bursts of current away from the module, which could take them for motion. Put them close to the module. The 100 kΩ keeps D7 at "no motion" if the module's wire comes off.

**Use 3V3 only.** Some sellers write that the AM312 takes up to 12 V, but a data sheet for it gives 3.6 V as the most. The order of its three pins also differs, so go by the marks on yours.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#motion-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It adds one thing that the hand wiring does not have: a transistor that is meant to protect the XIAO if the battery is connected the wrong way round. The two small capacitors at the radio are new too.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/motion_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| File in [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| [`motion_sensor.kicad_pro`](hardware/pcb/motion_sensor.kicad_pro) | Opening and changing the board in KiCad 9 |
| [`motion_sensor_gerbers.zip`](hardware/pcb/fabrication/motion_sensor_gerbers.zip) | The board maker |
| [`motion_sensor_parts_list.csv`](hardware/pcb/fabrication/motion_sensor_parts_list.csv), [`motion_sensor_placement.csv`](hardware/pcb/fabrication/motion_sensor_placement.csv) | Buying and fitting the parts. The shop's part numbers are left empty for you to choose |
| [`motion_sensor_schematic.pdf`](hardware/pcb/fabrication/motion_sensor_schematic.pdf), [`motion_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/motion_sensor_assembly_drawing.pdf) | Reviewing and building it |

> [!CAUTION]
> Do not order from board files downloaded before 26 December 2026, 11:10 India time. They had the plus sign of the capacitor C3 printed at its minus pin, and this kind of capacitor can burst when it is fitted backwards. If you have such a board, C3's plus goes to the square pad.

**To order,** choose 2 layers, 1.6 mm thick and a lead-free finish. The board is 64.8 × 29 mm. You also need a battery plug with wires (JST PH, 2 pins), a plug for the motion module (JST XH, 3 pins) and three M2 × 5 mm screws. We have no price for the board yet.

> [!NOTE]
> Measure your radio kit before you order. The height of the LoRa board's sockets (8.5 mm assumed), the thickness of both radio boards (1.2 mm) and the length of their pins are our estimates.

| Plug | What goes in |
|---|---|
| J1 BATTERY | The two wires from the case's spring contacts, plus at `+` |
| J2 MOTION | The motion module on about 8 cm of wire: its supply pin at `V+`, its output at `OUT`, its ground at `G` |

**To build it**

1. Solder the small parts first, then the capacitor C3 with its plus at `+`, then the two sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to plus. Check that the wires touch nothing else. Solder its 14 pins and the two wires, and cut them to 2 mm or less under the board.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program. Then unplug the USB cable, check the battery's polarity with a meter, and plug in the battery.
6. Fix the empty case to the wall with its four screws, and then screw the board onto its three posts. **Use no screw longer than M2 × 5,** because a longer one can come through the floor.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/motion_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case: motion module on the left, radio on the right](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Push the motion module into the tube behind the lid, until its dome stands out about 5 mm. Touch only its sides. Fix it with a small drop of hot glue in one of the tube's two gaps, and keep glue off the dome.
3. Solder everything as in the wiring diagram, with about 8 cm of wire to the module, so that the lid can come off. Insulate every joint. Cut the module's pins to about 3 mm.
4. Stick in the radio at the other end. Keep its antenna flat along the end wall beside it, as far from the motion module as it goes, and away from the battery. Screw on the lid.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Put the pack's two tabs into the slots, and press the other end down until it clicks.

### Hanging it up

The dome looks straight out of the lid. Sellers state a range of 3 to 5 m and a cone of about 100°. Nobody has measured that on this sensor yet.

1. Choose a wall that people walk across, not straight toward, because it notices movement across its view best. About 2 m high is a good start.
2. Fix the case with **all four screws**, with the lid off and before the circuit board goes in: two 4 mm pan head screws behind the pack (32 mm apart), and two 3.5 mm countersunk screws at the ends of the electronics bay (71.6 mm apart). With only the two behind the pack, a pull at the lid can crack the floor. Hang it on a wall only. On a ceiling the catch alone would carry the battery pack, and it is not made for that.
3. Put the pack in, and leave the room for a minute while the module settles.
4. Walk through, wait until the receiver's page says that motion is over, and try the edges of the room.

It sees warmth, so keep it away from direct sun, a stove, an AC's or heater's air stream, and curtains that blow about. It does not see through glass. To hide a part of its view, such as a neighbour's door or a pet's corner, stick a little opaque tape on that side of the dome.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports at once when motion begins and when it is over, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `motion` | whether somebody has moved within the last few minutes. It is left out for the first minute after the pack goes in |
| `count` | how often motion began since the battery pack was put in. Moving about for an hour counts once |
| `battery_mv`, `battery_low` | its battery |

The receiver shows motion, but it does not raise a warning for it. To get a message on your phone, or to switch something, make a rule for `motion` in Boodskap or in your LoRaWAN application.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `hold_min` | 5 | Minutes without movement until motion is over, 1 to 240 |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"hold_min": 10}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. In a busy room some reports are therefore late, and several visits can come in one report. `count` still has them all. A longer `hold_min`, such as 30, makes fewer reports.

## Battery

**Expected life: about 15 months with 20 visits a day, if your motion module draws the 0.015 mA that one user measured. About 9 months, if it draws the most that sellers state.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping, and looking at the module once a second | 0.7 |
| Motion module, 0.015 mA (up to 0.1 mA) | 0.4 (up to 2.4) |
| 24 hourly reports | 0.25 |
| 20 visits, which make 40 reports | 0.4 |
| **Together** | **about 3.2 (up to 5.2)** |

Sums like these tend to be hopeful, and a weak radio link shortens the life, so expect less until you have measured it. There is no solar panel, because it is too dark in most rooms. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The sensor stays on the wall.
2. Plug a standard USB cable and charger into the pack. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The sensor sees nothing while the pack is out or in the first minute after, and `count` starts again at 0. A second pack makes this short, or you can charge the pack in place. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell.

## Limits

- **Dry indoor places only.** Rain, or sun through an outside door, is not for this case.
- **Hot days.** It sees a person by the difference between warm skin and clothes and the wall behind. When the room is itself near 35 °C, it may notice people only close by, or not at all.
- **People who sit still.** It notices movement, not presence. A long `hold_min` helps when somebody reads or sleeps.
- **Pets** set it off too.
- **After each report it does not look for five seconds,** because its own radio could set it off. Somebody who only passes in those seconds is missed.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when each visit happened.
- **Privacy.** Motion says when people are at home and awake. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Tell the people who live with it, and do not use it to watch somebody in secret or in a bathroom.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the motion sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 160 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the strength of the catch (only simulated, on the shared case that this one uses), the wiring, the circuit board, the radio range, the battery life, how far and how wide it sees, how it does on hot days, how often it gives false signals, whether the pause after each report is long enough, and years of use.

**What to improve**

- One circuit board with its own certified radio module, the charger and the motion part. Today's [board](#circuit-board) still carries two bought radio boards.
- A better motion part with a stated current and view. Panasonic's PaPIRs EKMB series is made for battery devices, draws 0.001 to 0.006 mA while it waits, and costs several times as much.
- A lens chosen for the room: wide for a corner, a long narrow view for a corridor, or one that looks over pets.
- Measure the sleep current first, since it decides the battery life. Waking on the module's signal, in place of looking every second, saves some more.
- A battery and charger with a temperature sensor, and a USB-C socket that works with every cable.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Signs of tampering: the case opened or pulled off, or the dome covered.
- Software updates by radio or Bluetooth, and a test jig for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Use in an intrusion alarm | EN 50131-2-2 for passive infrared detectors, and EN 50131-5-3 for wireless ones. This design does not claim to meet them |
| Personal data | Motion in a home or workplace can be personal data. In India, look at the Digital Personal Data Protection Act, 2023 |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/motion_sensor`](firmware/motion_sensor) | The program. `motion_watch.h` watches the module, and can be used as it is with other motion modules that have a 3.3 V on/off output, if they keep it on for more than a second. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, and `board.py`, the short description it was made from |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
