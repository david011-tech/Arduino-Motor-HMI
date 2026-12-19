# Arduino Motor HMI

A DC motor control system using an **Arduino Uno** and a **Node-RED Dashboard HMI**. The project demonstrates concepts commonly used in PLC and industrial HMI systems, including start/stop control, speed setpoints, PWM motor control, serial communication, and controller feedback.

## Project Overview

The system allows a user to control a DC motor from a browser-based HMI created with Node-RED.

The HMI communicates with an Arduino Uno over USB serial communication. The Arduino processes the commands from the HMI and generates a PWM signal to control the motor through an external MOSFET driver.

### System Architecture

```text
Node-RED HMI
     |
     | USB Serial
     v
Arduino Uno
     |
     | PWM
     v
MOSFET Driver
     |
     v
DC Motor
```

## Current Features

- START motor command
- STOP motor command
- 0–100% speed setpoint
- PWM output control
- Node-RED browser-based HMI
- USB serial communication between Node-RED and Arduino
- Motor RUNNING / STOPPED status feedback
- Speed setpoint feedback
- PWM value feedback

## HMI Commands

Node-RED sends commands to the Arduino using serial communication.

Examples:

```text
START
STOP
SPEED:45
```

The Arduino interprets `SPEED:45` as a 45% speed command.

The speed percentage is converted to the Arduino's 8-bit PWM range of 0–255.

For example:

```text
0%   -> PWM 0
25%  -> PWM 63
50%  -> PWM 127
75%  -> PWM 191
100% -> PWM 255
```

## Arduino Feedback

The Arduino can send operating information back to Node-RED.

Example:

```text
STATUS:RUNNING
SPEED:45
PWM:114
```

This allows the HMI to display information reported by the controller instead of only displaying the commands sent by the operator.

## Hardware

- Arduino Uno
- Small DC motor
- MOSFET PWM motor driver module
- External motor power supply
- USB connection to computer
- Jumper wires
- Breadboard as needed

## Software

- Arduino IDE
- Node-RED
- FlowFuse Dashboard 2.0
- Node.js
- Git
- GitHub

## Serial Communication

The Arduino and Node-RED communicate at:

```text
9600 baud
8 data bits
No parity
1 stop bit
```

Commands are terminated using a newline character.

## Motor Speed Control

The HMI speed setpoint ranges from:

```text
0–100%
```

The Arduino converts this value to PWM:

```cpp
pwmOutput = map(speedSetpoint, 0, 100, 0, 255);
```

PWM is currently generated using **Arduino digital pin 9**.

## Project Goals

This project is intended to demonstrate the relationship between an HMI and a controller in a way similar to an industrial PLC system.

The Node-RED dashboard acts as the operator interface while the Arduino performs the controller and I/O functions.

Conceptually:

```text
Industrial System          This Project

HMI                        Node-RED Dashboard
 |                          |
PLC                        Arduino Uno
 |                          |
Output Module              PWM Output
 |                          |
Motor Driver / VFD         MOSFET Driver
 |                          |
Motor                      DC Motor
```

## Planned Improvements

Future additions may include:

- Actual motor RPM measurement
- Hall-effect sensor or encoder feedback
- Speed setpoint vs. actual speed display
- Arduino connection heartbeat
- Communication-loss alarm
- Motor runtime counter
- Alarm and fault indicators
- Speed trend graph
- Forward/reverse motor control using an H-bridge
- Improved HMI layout and styling
- Closed-loop motor speed control

## Repository Structure

```text
Arduino-Motor-HMI/
|
|-- Motor_Control_w_HMI/
|   `-- Motor_Control_w_HMI.ino
|
`-- README.md
```

## Status

**Work in Progress**

The Node-RED HMI and Arduino serial communication are functional. Motor-driver integration and additional feedback features are being developed.
