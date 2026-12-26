# Fish Tank Monitor

A battery monitor for a home aquarium that you can print and build yourself. It warns when the water is too warm, too cold or too low: a failed heater, a hot afternoon, a power cut, a leak, or simply evaporation.

![How the glass tube and the float hang on the tank's rim, with the case beside the tank](docs/images/on_the_tank.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Measures the water's temperature** every two minutes, and warns after half an hour outside your limits.
- **Watches the water level** with a float switch that you slide to the lowest level you accept. A broken wire warns too.
- **Beeps by itself.** In a power cut the heater and the air pump stop, and the receiver and the Wi-Fi are off as well. The monitor goes on with its own battery.
- **Keeps metal, electronics and printed parts out of the water.** [More below](#what-touches-the-water).
- **Runs for a long time on one charge.** The battery pack snaps out and charges from any USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway. You can switch later without opening it.

It does not measure oxygen, pH or ammonia, and it switches nothing on or off.

## How it fits together

![Cutaway of the fish tank monitor: the glass tube and the float hang in the water from the clip on the tank's rim, and the case is beside the tank](docs/images/cutaway.png)

![Exploded view of the fish tank monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## What touches the water

| Part | Material |
|---|---|
| Test tube, with the temperature probe dry inside it | borosilicate glass |
| Pipe and end cap that hold the float | CPVC, made for drinking water |
| Float switch | polypropylene |
| Seals | aquarium silicone |

The steel probe stays dry because cheap ones are of unknown steel, which can rust, above all in salt water. The printed clip and caps stay above the water.

> [!CAUTION]
> These are materials that aquarium keepers commonly use, but this combination has not been tested with fish, shrimps or corals.
> - Buy a float switch that is polypropylene all over, with a **plastic** ring at the end of its stem and not a metal one.
> - Buy pipe marked for drinking water. Join it with aquarium silicone, never with pipe cement.
> - Use silicone sold for aquariums. Bathroom silicone often holds a poison against mould.
> - Let the silicone cure for as long as its label says, and rinse everything in plain water without soap.
> - Hang the finished parts in a bucket of water for a day. Do not use them if the water smells or looks oily.

## When it warns

| What | First setting | Beeps |
|---|---|---|
| Water above 30 °C | for 30 minutes | 3 |
| Water below 22 °C | for 30 minutes | 3 |
| The probe stops answering | for 10 minutes | 3 |
| Water below the float | for 30 minutes | 2 |

It beeps every minute at first, and every ten minutes after a quarter of an hour. A long water change sets off the level warning too, which ends a minute after the tank is full again.

> [!NOTE]
> The first limits are meant for common tropical fish. **Look up your own fish and change them.** Goldfish, for example, like it cooler, and discus warmer. All limits and the beeper can be changed from the receiver's web page.

## Parts and cost

About **₹2,800** for one monitor, before delivery. The prices come from Indian shops' pages and search results in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| DS18B20 steel probe, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)) | 64 |
| Vertical float switch, all polypropylene, M10 thread. For example SEN-PPI35, listed for aquariums ([Matha Electronics](https://www.mathaelectronics.com/product-category/electronic-components-hardwares/electro-mechanical-devices/switches/water-level/)) | 175 |
| Borosilicate test tube without rim, 16 × 150 mm ([Moglix](https://www.moglix.com/borosil-20ml-borosilicate-glass-culture-test-tube-without-rim-9820u18/mp/msn39yrm2lyp5q)) | 30 |
| CPVC drinking-water pipe, ½ inch (15.9 mm outside), 60 mm long, and one end cap | 40 (est.) |
| Aquarium silicone, small tube | 120 (est.) |
| Nylon M6 × 20 mm screw and nut | 20 (est.) |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistors 4.7 kΩ and 1 kΩ | 5 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Wall screws with plugs: 2 pan head of 4 mm, 2 countersunk of 3.5 mm | 20 (est.) |
| About 90 g of PETG or ASA filament | 90 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, small nylon cable ties, epoxy, a spoon or two of aquarium sand | 170 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure what you bought before you print. The sellers do not state every size.
> - **Spring contacts and charger board:** change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt).
> - **Test tube:** if it has a rim, change `tube_d` in [`cap.part.txt`](hardware/source/cap.part.txt).
> - **Battery cell:** the pack is made for 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. Undyed filament is the better choice for the clip and the caps, because drops can fall from them into the tank.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `rim_clip.stl` | 1. Fits glass up to about 13 mm thick |
| `tube_cap_print_2.stl` | 2 |

> [!NOTE]
> **Files from before 25 December 2026, 23:00 India time:** print the case, the pack shell and the pack cover again. In the older ones the holes for the cover's screws were missing or too shallow, and the latch was weak or may not have let go. In a simulation (PETG at 40 °C) the new case held a 20 N pull at the lid with a factor of about 8 on four wall screws, and the new pack held 20 N with a factor of 2.3 or more. These are estimates, not tests of printed parts. Print one pack first and try the latch.

[`fish_tank_monitor_plate.3mf`](hardware/fish_tank_monitor_plate.3mf) holds the parts together, and [`fish_tank_monitor.step`](hardware/fish_tank_monitor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Probe, red | 3V3 |
| Probe, black | GND |
| Probe, yellow | D0 |
| 4.7 kΩ resistor | Between D0 and 3V3 |
| Float switch, one wire | D7 through 1 kΩ |
| Float switch, other wire | GND |
| Buzzer board VCC, GND | 3V3, GND |
| Buzzer board I/O | D6 |

> [!IMPORTANT]
> **Cut the XIAO's D0 pin before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. Pressing that button would cut off the temperature reading.
> 1. D0 is the first pin on the left with the USB socket at the top. Cut it flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that one pin out of it instead.
> 2. Join the boards. With no battery, no USB and nothing else wired to D0, measure between D0 and 3V3. The meter must not show about 10 kΩ. If it does, the pin still touches the radio board.
> 3. Then solder the probe's yellow wire and the 4.7 kΩ resistor to D0 on the XIAO itself.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

**The float switch has to be closed while the float is up.** Check it with a meter. If it is the other way round, take off the ring at the end of the stem, turn the float over, and put the ring back.

## Circuit board

The pictures of the board are [at the top of this page](#fish-tank-monitor).

The board replaces the wiring above, the two loose resistors and the buzzer board. The radio boards are the same bought ones, and the program does not change. Soldering by hand as in the wiring diagram remains the other way to build it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/fish_tank_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | What it is |
|---|---|
| `fish_tank_monitor.kicad_pro` | The design, for KiCad 9 |
| [`fish_tank_monitor_gerbers.zip`](hardware/pcb/fabrication/fish_tank_monitor_gerbers.zip) | What the board maker needs |
| [`..._parts_list.csv`](hardware/pcb/fabrication/fish_tank_monitor_parts_list.csv), [`..._placement.csv`](hardware/pcb/fabrication/fish_tank_monitor_placement.csv) | Parts and their places. Shop part numbers are left empty, because we could not check them |
| [`..._schematic.pdf`](hardware/pcb/fabrication/fish_tank_monitor_schematic.pdf), [`..._assembly_drawing.pdf`](hardware/pcb/fabrication/fish_tank_monitor_assembly_drawing.pdf) | For whoever reviews or builds it |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small flat parts. The sockets, the buzzer and the two radio boards are soldered by hand.

**What is different from the hand wiring:** the LoRa board lies beside the XIAO and not on it, and its D0 pin is not connected. So **you do not cut the D0 pin for this board**. A small transistor protects the XIAO if the battery is plugged in the wrong way round, and another one drives the buzzer.

| Plug | What goes in |
|---|---|
| BATTERY, 2 pins, 2.0 mm (JST PH) | The spring contacts in the case, + and − as marked |
| PROBE, 3 pins, 2.5 mm (JST XH) | Probe: red to 3V, yellow to D, black to G |
| FLOAT, 2 pins, 2.5 mm (JST XH) | Float switch, either way round |

**Putting it together**

1. Solder the small parts if the maker has not, then the sockets and the buzzer, with its + at the mark.
2. Solder a short, stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with the wires through the two inner holes, + to +. Check that the wires touch nothing else, solder the 14 pins and the two wires, and cut them to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program.
6. Unplug USB. Fix the case with its four wall screws. Bring in the cables, crimp their plugs on inside the case, and put a cable tie round each just inside the wall. Fix the board on its three posts with **M2 × 5 mm screws**. Longer ones can come through the floor.
7. Check the battery's polarity with a meter, and plug it in without USB.

The sizes of the XIAO and the LoRa board come from Seeed's own board files. **Not confirmed:** the height of the LoRa board's sockets (8.5 mm assumed), the thickness of both boards, the buzzer's pin spacing (7.6 mm) and the pin order of the SS8550 transistor (1 base, 2 emitter, 3 collector). Measure or look them up before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire 2.3.8**. OneWire prints a "fallback mode" warning for this board, which is expected.
3. Open `firmware/fish_tank_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It should beep once when it starts. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case, with the clip, the glass tube and the float in front](docs/images/inside.png)

**The case**

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring in both cables. Put a cable tie round each one just inside the wall, so that it cannot be pulled out.
3. Cut the XIAO's D0 pin and check it with a meter, [as described above](#wiring). Then solder everything as in the wiring diagram, and insulate every joint. Leave the boards outside the case for now.
4. Fix the case beside the tank, as described under "On the tank". The two screws at the ends lie under the electronics, so they go in first. Then stick in the radio, and stick the buzzer board onto two of the round posts with foam tape, facing up toward the slots in the lid. Keep the antenna flat along a side wall. Screw on the lid.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.

**The parts for the tank**

1. Put the probe into the glass tube with about 5 cm of clean, dry aquarium sand. The sand holds it and leads the heat. Slip on a cap, with the cable in its slot.
2. Drill a 9 mm hole through the middle of the end cap. Lead the float's cable through it and through the pipe, and screw the float's thread into the plastic. Drill wider if your thread is thicker.
3. Seal the thread and the joint between cap and pipe with aquarium silicone. Fill the pipe's lower end with it too, so that no water reaches the wires. Let it cure, and slip on the other cap.
4. Tie the tube and the pipe into the clip's grooves with two nylon ties each. Make them snug, but do not strain the glass.

**On the tank**

> [!WARNING]
> Unplug the heater, the pump and the light before you put your hands into the water.

1. Hang the clip on the rim and turn the nylon screw with two fingers, with a scrap of cured silicone between it and the glass. The water should be at least 2 cm below the rim, so that the clip stays dry. A tank with a frame round its rim or a close lid needs a notch or another clip.
2. Slide the glass tube so that the probe's end is well under water and the open end stays about 3 cm above the rim. Keep it away from the heater and the filter's outlet.
3. Slide the pipe so that the middle of the float is at the lowest level you accept. In this clip that is about 5 cm below the rim or deeper.
4. The case belongs beside the tank, away from splashes and never above the water. Fix it with **four screws**: two pan head ones of 4 mm behind the pack, and two countersunk ones of 3.5 mm at the ends of the electronics bay. With the two behind the pack alone, a pull at the lid can crack the floor. Strong mounting tape over the whole back also works on a smooth surface. "FISH TANK" reads upright when the cables leave downward. **Let the cables hang in a loop that is lower than the case,** so that water drips off instead of running in.
5. Put the pack in: tabs first, then press the other end down until it clicks. The monitor beeps once.

Test it: hold the float down for half an hour, or set `alarm_delay_min` to 1 for the test.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there, where you can name it and change its settings. It reports every half hour, and at once when a warning starts or ends:

| Name | Meaning |
|---|---|
| `temperature_c` | the water's temperature |
| `alarm` | the water is too warm or too cold |
| `water_low` | the water is below the float |
| `sensor_fault` | the probe does not answer |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 1800 | Time between reports |
| `high_c`, `low_c` | 30, 22 | Limits of the water |
| `alarm_delay_min` | 30 | How long there has to be trouble before it warns |
| `offset` | 0 | Added to the temperature, in tenths of a degree |
| `buzzer` | 1 | 0 for no beeps |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the monitor again.

To set `offset`, compare with a thermometer you trust after the tube has hung in the water for an hour. If the monitor shows 25.4 and the thermometer 25.0, the offset is −4.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"high_c": 28}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: a little over a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day, half of it the cell's own loss, from about 1500 usable mAh. Long warnings and a weak radio link shorten it.

There is no solar panel, because a room is too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The cables and the parts in the tank stay where they are.
2. Take the pack away from the tank, and plug in a standard USB-C cable and charger. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The monitor watches nothing while the pack is out. A second pack avoids that gap. The receiver says when the battery is low.

> [!WARNING]
> - Do not charge the pack in the case on the tank. Keep chargers away from the water.
> - Charge where you can see it, on a hard, dry surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented, wet or unprotected cell.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **You have to hear it.** The beeper is small. Messages need the receiver, its power and your internet.
- **It does not notice a power cut itself,** only what follows. Without an air pump, a crowded tank can run out of oxygen long before the temperature changes. The [Power Cut Alarm](https://github.com/boodskap/power-cut-alarm) tells you at once.
- **It is slow on purpose.** Glass and sand delay the reading. How much has not been measured.
- **Accuracy.** The DS18B20's maker states ±0.5 °C, and many cheap probes hold copies of the chip. Compare yours with a good thermometer.
- **The float can stick.** Snails, algae and lime build up. Wipe it and move it by hand every month. If it sticks at the top, low water goes unnoticed.
- **Glass breaks.** Take the tube out before you move stones or clean the tank, and mind large, lively fish.
- **The case is not waterproof.** Salt spray gets everywhere near a sea-water tank and corrodes electronics, so keep the case well away from it.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the fish tank monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 250 x 225 x 100 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This repository is a start for a company that wants to take it further.

- **Untested so far:** every print and fit, the wiring, the circuit board, the range, the battery life, the seals, and how closely the reading follows the water.
- **Improve:** one moulded, sealed probe that joins temperature and level; a splash-proof case with a cable gland; a clip for framed tanks; one circuit board with its own certified radio module in place of the two bought boards; a level sensor with no moving part; a button to silence it during a water change.
- **Look at:** tests of the wetted parts with fish, shrimps and plants over weeks, also in salt water; equipment type approval for the radio in India (WPC); BIS registration for the lithium cell (IS 16046); a splash rating for the case (IEC 60529).

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/fish_tank_monitor`](firmware/fish_tank_monitor) | The program. `fish_tank_monitor.ino` and `tank_logic.h` are about fish tanks. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The [circuit board](#circuit-board) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too.
