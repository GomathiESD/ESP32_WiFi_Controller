# ESP32 Wi-Fi Audio Control and Analysis Dashboard

## 1. Project Overview

This project implements an ESP32-based Wi-Fi audio control system with a Python Flask dashboard. It allows users to control media playback on an Android phone through a web interface.

The ESP32 operates as a Wi-Fi access point and provides HTTP endpoints to receive media-control commands. The Python dashboard communicates with the ESP32 and uses Android Debug Bridge (ADB) to send the corresponding media-control commands to the connected Android phone.

## 2. Project Objectives

- Establish wireless communication using the ESP32.
- Create an HTTP server for receiving control commands.
- Control media playback using a web dashboard.
- Display audio-related measurements and visualizations.
- Demonstrate embedded-system and Python integration.

## 3. Hardware Requirements

- ESP32 development board
- Android smartphone
- USB cable for ESP32 programming
- Computer or laptop

## 4. Software Requirements

- Visual Studio Code
- PlatformIO IDE extension
- Arduino framework
- Python
- Flask
- Android Debug Bridge (ADB)

## 5. Project Structure

```text
ESP32_WiFi_Controller/
│
├── .pio/
│   └── build/
│
├── .vscode/
│   ├── c_cpp_properties.json
│   ├── extensions.json
│   └── launch.json
│
├── include/
│   └── README
│
├── lib/
│   └── README
│
├── src/
│   └── main.cpp
│
├── test/
│   └── README
│
├── .gitignore
├── platformio.ini
└── README.md
```

## 6. ESP32 Implementation

The ESP32 is programmed using the Arduino framework in C++.

The firmware performs the following operations:

1. Initializes serial communication.
2. Configures the ESP32 in Wi-Fi Access Point mode.
3. Starts a Wi-Fi network named `ESP32_Audio_Analyser`.
4. Starts an HTTP web server on port 80.
5. Handles incoming HTTP requests.
6. Accepts the commands play, pause, next and previous.
7. Maintains the last received command.

### HTTP Endpoints

| Endpoint | Function |
|---|---|
| `/` | Displays ESP32 server status |
| `/status` | Returns the current status and last command in JSON format |
| `/control?action=play` | Sends a play command |
| `/control?action=pause` | Sends a pause command |
| `/control?action=next` | Sends a next-track command |
| `/control?action=previous` | Sends a previous-track command |

## 7. Dashboard Implementation

The Python Flask dashboard provides a web-based interface for sending media-control commands.

The dashboard communicates with the ESP32 using HTTP requests. Android Debug Bridge is used by the host computer to send media-control events to the Android smartphone.

The dashboard also provides audio-related measurements and visualizations using microphone input connected to the host computer.

## 8. Working Principle

1. The ESP32 creates its own Wi-Fi access point.
2. The dashboard communicates with the ESP32 through HTTP.
3. The ESP32 receives and validates the requested command.
4. The dashboard uses ADB to forward the media-control action to the Android phone.
5. The Android phone performs the corresponding media action.
6. The dashboard displays the available audio measurements and visualizations.

## 9. Current Implementation

The following features are implemented:

- ESP32 Wi-Fi Access Point configuration.
- HTTP server and request handling.
- Media-control command validation.
- Status monitoring through JSON.
- Flask-based dashboard.
- Android media control through ADB.
- Microphone-based audio visualization and analysis.

## 10. Future Enhancements

- Implement stack, queue and linked-list data structures.
- Introduce object-oriented programming concepts.
- Improve command handling using suitable software design patterns.
- Add enhanced error handling and system monitoring.
- Explore direct audio capture and streaming integration.

## 11. Conclusion

The project demonstrates wireless communication between an ESP32, a Python-based dashboard and an Android smartphone. It combines embedded C++ programming, HTTP communication, Python application development and media control to implement an integrated audio-control system.