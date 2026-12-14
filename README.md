::: {align="center"}
# 🎮 TILT BD CONSOLE

### Move. Tilt. Play.

**A motion-controlled arcade gaming platform powered by ESP32 +
MPU6050.**

[![Platform](https://img.shields.io/badge/Platform-Web%20Arcade-6f42c1?style=for-the-badge)](#-project-overview)
[![Hardware](https://img.shields.io/badge/Hardware-ESP32-00979D?style=for-the-badge&logo=espressif)](#-hardware-requirements)
[![Sensor](https://img.shields.io/badge/Sensor-MPU6050-orange?style=for-the-badge)](#-circuit-connections)
[![Country](https://img.shields.io/badge/Made%20in-Bangladesh-006a4e?style=for-the-badge)](#-project-information)

**Fifty Games. One Board You Tilt.**
:::

------------------------------------------------------------------------

## 📑 Quick Navigation

-   [Project Overview](#-project-overview)
-   [Features](#-features)
-   [Hardware Requirements](#-hardware-requirements)
-   [Circuit Connections](#-circuit-connections)
-   [How It Works](#-how-it-works)
-   [Getting Started](#-getting-started)
-   [Controls](#-controls)
-   [Project Structure](#-project-structure)
-   [Troubleshooting](#-troubleshooting)
-   [Roadmap](#-roadmap)
-   [Contributing](#-contributing)
-   [License](#-license)

------------------------------------------------------------------------

## 🚀 Project Overview

**TILT BD CONSOLE** is an experimental motion-controlled gaming
platform. It transforms a small ESP32-based handheld controller into an
input device for a browser-based arcade.

Instead of relying only on a keyboard or a conventional joystick,
players tilt the controller to move in games. The MPU6050 measures
motion, the ESP32 processes the sensor readings, and the browser
receives the controller data over USB using the **Web Serial API**.

> \[!NOTE\] The web arcade is designed for a desktop browser that
> supports the Web Serial API. Google Chrome and Microsoft Edge are
> suitable options.

## ✨ Features

  -----------------------------------------------------------------------
  Feature                             Description
  ----------------------------------- -----------------------------------
  🎮 Browser arcade                   A collection of 50 playable
                                      mini-games

  📐 Motion control                   Tilt-based input using MPU6050

  ⚡ Embedded controller              ESP32 development board

  🔘 Two action buttons               Physical Button A and Button B

  🔌 USB connection                   Serial communication through Web
                                      Serial

  🎚️ Input tuning                     Sensitivity, smoothing and deadzone
                                      controls

  🌗 Themes                           Day and night appearance

  🌐 Languages                        Bangla and English interface

  ⌨️ Keyboard fallback                Play with keyboard when a
                                      controller is not connected
  -----------------------------------------------------------------------

## 🧰 Hardware Requirements

  Component            Quantity Purpose
  ----------------- ----------- --------------------------------
  ESP32 DevKit V1             1 Main microcontroller
  MPU6050                     1 Accelerometer and gyroscope
  Push button                 2 Action inputs
  Jumper wires        As needed Connections
  USB data cable              1 Power and serial communication

## 🔌 Circuit Connections

### MPU6050 → ESP32

  MPU6050 Pin   ESP32 Pin
  ------------- -----------
  VCC           3.3V
  GND           GND
  SDA           GPIO 21
  SCL           GPIO 22

### Push Buttons → ESP32

  Button       ESP32 GPIO
  ---------- ------------
  Button A        GPIO 14
  Button B        GPIO 27

The controller firmware uses the ESP32's internal pull-up configuration
for the buttons. Connect each button between its GPIO pin and GND.

## 🧠 How It Works

``` mermaid
flowchart TD
    A[Player tilts controller] --> B[MPU6050 measures motion]
    B --> C[ESP32 calculates roll and pitch]
    C --> D[USB Serial data stream]
    D --> E[Browser Web Serial API]
    E --> F[Arcade input processing]
    F --> G[Game responds to movement]
    H[Button A and Button B] --> C
```

### Serial Data Format

The controller sends four comma-separated values:

``` text
roll,pitch,buttonA,buttonB
```

Example:

``` text
12.5,-8.3,0,1
```

  Value       Meaning
  ----------- -----------------------------
  `roll`      Side-to-side tilt angle
  `pitch`     Forward/backward tilt angle
  `buttonA`   Button A state
  `buttonB`   Button B state

Button values depend on the firmware's pressed/released logic. The
browser parser must use the same convention.

## 🏁 Getting Started

### 1. Prepare the hardware

-   [ ] Connect the MPU6050 to ESP32 using the wiring table.
-   [ ] Connect Button A to GPIO 14 and GND.
-   [ ] Connect Button B to GPIO 27 and GND.
-   [ ] Connect the ESP32 to your computer using a USB data cable.

### 2. Upload the firmware

-   [ ] Install the ESP32 board package in Arduino IDE.
-   [ ] Install the MPU6050 library required by the firmware.
-   [ ] Open the controller `.ino` file.
-   [ ] Select the correct ESP32 board and COM port.
-   [ ] Upload the firmware.
-   [ ] Open Serial Monitor at **115200 baud** to verify the data
    stream.
-   [ ] Close Serial Monitor before connecting from the browser.

### 3. Launch the web arcade

-   [ ] Open the web arcade in a supported desktop browser.
-   [ ] Connect the ESP32 over USB.
-   [ ] Select **Connect Controller**.
-   [ ] Choose the ESP32 serial port in the browser prompt.
-   [ ] Hold the controller level.
-   [ ] Press **Set Level** to calibrate the neutral position.
-   [ ] Choose a game and start playing!

> \[!IMPORTANT\] Web Serial generally requires a secure context (such as
> HTTPS or localhost) and a browser that implements the API. A USB cable
> must support data, not just charging.

## 🎮 Controls

  Controller Input   Typical Action
  ------------------ ----------------------------
  Tilt left          Move left
  Tilt right         Move right
  Tilt forward       Move forward
  Tilt backward      Move backward
  Button A           Primary action
  Button B           Secondary action
  Arrow keys         Keyboard movement fallback
  Space              Button A fallback
  Shift              Button B fallback

*Exact actions may differ between games.*

## 📂 Project Structure

``` text
tilt-bd-console/
├── README.md
├── firmware/
│   └── tilt_controller.ino
├── web/
│   └── index.html
├── images/
│   ├── controller.jpg
│   └── arcade-preview.png
└── LICENSE
```

Adjust the filenames to match the files you actually upload.

## 🛠️ Technology Stack

-   **Embedded hardware:** ESP32, MPU6050
-   **Firmware:** Arduino C++
-   **Frontend:** HTML5, CSS3, JavaScript
-   **Rendering:** HTML Canvas API
-   **Communication:** USB Serial and Web Serial API

## 🧩 Troubleshooting

```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Controller does not appear in the
browser`</strong>`{=html}
```{=html}
</summary>
```
1.  Check that the USB cable supports data transfer.
2.  Confirm that the ESP32 is powered and detected by the computer.
3.  Close Arduino Serial Monitor or any other app using the COM port.
4.  Use a browser with Web Serial support.
5.  Reconnect the controller and retry.

```{=html}
</details>
```
```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Controller connects but games do not
respond`</strong>`{=html}
```{=html}
</summary>
```
1.  Confirm that serial output follows `roll,pitch,buttonA,buttonB`.
2.  Check the baud rate expected by both firmware and browser.
3.  Verify that the browser parser uses the same button-state
    convention.
4.  Hold the controller level and use **Set Level**.
5.  Adjust sensitivity, smoothing and deadzone.

```{=html}
</details>
```
```{=html}
<details>
```
```{=html}
<summary>
```
`<strong>`{=html}Motion is reversed or too sensitive`</strong>`{=html}
```{=html}
</summary>
```
-   Use the **Flip X** or **Flip Y** controls if available.
-   Adjust sensitivity.
-   Increase smoothing if the readings are noisy.
-   Increase deadzone if small movements cause unwanted input.

```{=html}
</details>
```
## 🗺️ Roadmap

-   [x] ESP32 and MPU6050 controller concept
-   [x] Two-button input design
-   [x] Browser-based arcade concept
-   [x] USB serial controller communication
-   [ ] Publish assembly and enclosure guide
-   [ ] Add controller calibration guide
-   [ ] Add gameplay demonstration videos
-   [ ] Test and document compatibility across browsers

## 🤝 Contributing

Contributions, bug reports, ideas and game suggestions are welcome.

1.  Fork this repository.
2.  Create a feature branch.
3.  Make your changes.
4.  Test the controller and browser experience.
5.  Open a pull request with a clear description.

If you find a bug, include your browser, operating system, ESP32 board
version and steps to reproduce it.

## 📸 Screenshots & Demo

Add your own project photos, arcade screenshots and demonstration video
here.

``` text
images/controller.jpg
images/arcade-preview.png
```

## 📌 Project Information

  Field           Details
  --------------- ----------------------------------
  Project         TILT BD CONSOLE
  Category        Embedded Systems · Motion Gaming
  Controller      ESP32 + MPU6050
  Interface       Browser-based arcade
  Communication   USB Serial
  Origin          Bangladesh 🇧🇩

## 📜 License

Choose and add a license file before distributing the source code. For
example, an MIT License can be used if you want to permit broad reuse
with attribution. Make sure you have the rights to license every
included asset and dependency.

------------------------------------------------------------------------

::: {align="center"}
### TILT BD CONSOLE

**Move. Tilt. Play. 🇧🇩**

*Built with curiosity, embedded technology and a love for games.*
:::
