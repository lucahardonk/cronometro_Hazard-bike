# Cronometro Hazard Bike

A pump-track lap timer: an infrared barrier times every lap, a giant 4-digit 7-segment sign turns green when you beat your best lap and red when you're slower, and a voice-guided desktop GUI saves each rider's times so they can compare.

![Type: Personal project](https://img.shields.io/badge/Type-Personal%20project-blue)
![Status: Deployed](https://img.shields.io/badge/Status-Deployed%20%E2%80%94%20in%20use-brightgreen)
![Category: Robotics](https://img.shields.io/badge/Category-Robotics-red)
![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)
![Processing](https://img.shields.io/badge/Processing-006699?logo=processingfoundation&logoColor=white)

![Cronometro Hazard Bike poster: rider crossing the infrared timing line under the large lap-time display](project_poster.png)

▶️ [Watch the demo](video5819073343344617693.mp4)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [Project structure](#structure)
- [File guide](#files)
- [Installation and setup](#setup)
- [Project photos](#photos)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)
- [Future work](#future)

<a id="project-description"></a>
## 🎯 Project Description

This is one of my early projects. I built it for an indoor wooden pump track used by MTB riders. Riders wanted to know their lap times and whether they were getting faster. The timer gives instant feedback on a sign big enough to read while riding. A laptop next to the track keeps a personal history for every rider and a track record to beat.

It was also my **very first GUI**. Because it combines a sensor (the infrared barrier), physical actuation (the light-up display) and software (the rider GUI), I count it as a robotics project.

<a id="operation"></a>
## ⚙️ How It Works

1. **A rider registers on the laptop.** A recorded voice welcomes them, and they type their name. This creates their personal results file.
2. **Every pass through the infrared barrier ends a lap.** The Arduino catches the beam break on a hardware interrupt and computes the lap time. It ignores repeated triggers less than 3 seconds apart, so a wheel and a body don't count as two laps.
3. **The sign shows the lap time** on four big digits:
   - 🟢 **Green**: new personal best.
   - 🔴 **Red**: slower than your best.
   - A buzzer beeps on every completed lap.
4. **The Arduino sends the lap time over USB serial to the GUI.** The GUI then:
   - adds the lap to a live *time vs. laps* graph
   - updates the lap speed gauge (km/h), average speed and distance ridden
   - shows the rider's best lap and the all-time track record (*"tempo da battere"*)
5. **The voice assistant speaks**:
   - every 5 laps (lap 5 up to lap 50)
   - whenever the rider sets a new best time
6. **Times are saved.** Every lap goes to `<rider name>.txt`. If a rider beats the track record, their name and time become the new "king of the track".

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| Arduino | Lap timing, display and colour control, buzzer | Wrote the firmware: interrupt-based timing, lap debounce, digit encoding, best-lap logic |
| Infrared barrier (photocell) | Detects the rider crossing the line | Mounted it on 3D-printed supports and wired it to interrupt pin 2 |
| 4 × 74HC595 shift registers ("7-seg drivers") | Turn 3 Arduino pins into 32 segment outputs | Designed the chain (Fritzing schematic) and the segment bit patterns |
| 4 × 16-channel relay boards | Switch the high-power light segments and the red/green/blue colour lines | Hand-soldered and wired all channels |
| Processing + ControlP5 + Meter + Minim | Rider GUI: login, live graph, speed gauge, voice playback | Designed and programmed the whole GUI (my first one) |
| Recorded WAV voice lines | Spoken welcome, lap milestones, "best time" messages | Integrated the recorded audio prompts into the GUI flow |
| Wood + 3D-printed parts | Display frame, sensor and regulator housings | Built the wooden digit frames; designed the printed parts in SolidWorks |

### 🔍 Engineering Spotlight: Driving a giant display from 3 pins

**Why I used it:** a 4-digit sign has 28 segments plus the colour channels. That's far more outputs than an Arduino has, and each segment is too much load for a microcontroller pin.

**Implementation:**
- Four 74HC595 shift registers are daisy-chained, so the Arduino only needs **clock, latch and data** (`shiftOut()` in [`cronometro_3.0.ino`](cronometro_3.0/cronometro_3.0_arduino/cronometro_3.0/cronometro_3.0.ino)).
- Each digit value is turned into a byte pattern that drives the relay boards, and the relays switch the actual light segments.
- Separate outputs select the red, green and blue lines, so the whole sign changes colour based on the lap result.
- The chain is drawn in the [shift-register schematic](5819073343804608891.jpg) and in [`bit_shifter.fzz`](bit_shifter.fzz).

<a id="structure"></a>
## 🔧 Project Structure

```
IR barrier ──interrupt──▶ Arduino ──3 wires──▶ 4× 74HC595 ──▶ 4× 16-ch relay boards ──▶ 7-segment light sign
                            │  └──▶ RGB colour relays + buzzer
                            └──USB serial (lap time in ms)──▶ Laptop GUI (Processing)
                                                               ├─ rider login + voice assistant
                                                               ├─ live graph, speed gauge, stats
                                                               └─ per-rider .txt files + track record
```

The **Arduino** owns everything time-critical: timing, debounce and the display. The **laptop** only receives finished lap times, which keeps the timing accurate even if the GUI is slow.

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`cronometro_3.0/cronometro_3.0_arduino/cronometro_3.0/cronometro_3.0.ino`](cronometro_3.0/cronometro_3.0_arduino/cronometro_3.0/cronometro_3.0.ino) | Arduino firmware: lap timing, display encoding, red/green logic |
| [`cronometro_3.0/Gui_pump_V3_native/`](cronometro_3.0/Gui_pump_V3_native) | Processing GUI. Entry point `Gui_pump_V3_native.pde`. Graph, buttons, voice assistant and stats are in separate tabs |
| `cronometro_3.0/source_wav/` | Recorded voice prompts |
| `cronometro_3.0/digit_test_reliability/` | Test sketch for checking the digits and relays |
| `bit_shifter.fzz`, `bit_shifter_2.fzz` | Fritzing wiring of the shift-register chain |
| `OLD/` | Earlier versions: v2.0 firmware, LCD and radio experiments, datasheets, SolidWorks parts for the sign and sensor supports |

<a id="setup"></a>
## 🚀 Installation and Setup

**Requirements:**
- **Hardware:** Arduino board, IR barrier, the 74HC595 chain and relay boards described below.
- **Software:**
  - Arduino IDE for the firmware.
  - Processing (Java mode) on a Linux PC, with the **ControlP5**, **Meter** and **Minim** libraries.

1. **Prepare:** wire the IR barrier to pin 2, the buzzer to pin 3, and the shift-register chain to pins 5 (data), 6 (latch) and 7 (clock). Connect the colour relays to A3–A5 and the dot to A0–A2.
2. **Configure:** in the GUI, adjust the following:
   - the serial port index in `Serial.list()[...]`
   - `track` (lap length in metres, used for the speed calculation)
   - the absolute paths (`/home/pumptrack/...`) for your machine
3. **Run:** flash `cronometro_3.0.ino` to the Arduino, then run `Gui_pump_V3_native.pde` in Processing.
4. **Verify:** the buzzer beeps at power-on and the welcome voice plays. Walk through the barrier twice: the sign shows the lap time and the GUI adds a point to the graph.

<a id="photos"></a>
## 🖼️ Project Photos

![Finished 7-segment sign lit up with RGB segments](5819073343804608892.jpg)

*The finished sign lit up. Each segment is a light bar switched by the relay boards.*

![Wooden digit frames before wiring](5819073343804608893.jpg)

*The hand-built wooden frames for the digits, before the lights and wiring went in.*

![The sign installed above the indoor wooden pump track](5819073343804608895.jpg)

*Installed above the pump track, where riders can read it mid-lap.*

![GUI welcome screen](cronometro_3.0/Gui_pump_V3_native/welcome_page.JPG)

*The GUI welcome page shown before a rider logs in.*

<a id="hardware"></a>
## 🧩 Hardware and Components

![Schematic of the four daisy-chained 74HC595 shift registers driving the four digits](5819073343804608891.jpg)

| Component | Quantity | Function |
| --- | ---: | --- |
| Arduino board | 1 | Timing, display control, serial link to the PC |
| Infrared barrier (photocell) | 1 | Start/finish line sensor on interrupt pin 2 |
| 74HC595 shift register | 4 | One per digit, daisy-chained |
| 16-channel 5 V relay board | 4 | Switch the light segments and colour lines |
| Buzzer | 1 | Lap and power-on beeps (pin 3) |
| Linux laptop | 1 | Runs the Processing GUI and stores rider data |
| Wooden frames + 3D-printed supports | — | Sign structure, photocell and voltage-regulator housings |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** did the whole project: concept, electronics, the hand-soldered relay and display wiring, Arduino firmware, Processing GUI, voice assistant, mechanical parts and installation.

<a id="future"></a>
## 🔭 Future Work

- **What I'd do differently:**
  - Replace the four hand-soldered 16-channel relay boards and 7-segment drivers with **addressable LED strips**.
  - With almost no hardware in between, the display would be cheaper and faster to build.
  - It would also have no mechanical relays that can wear out after long use.
- **What I learned:**
  - The infrared barrier has worked fine for years and the timer is still in use.
  - Dust can still trigger false relay switching.
  - Making something work on the bench and **deploying it** in a real, dusty environment are very different things.
