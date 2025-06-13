---
title: Infrared Sensor - Software Design Report
author: Mazen Almodares
studentnumber: 555431
email: 555431@student.saxion.nl
date: 05/06/2025
---

# Software Design Report – Infrared Sensor

## 1. Introduction

This software design report describes the Infrared Sensor component of our autonomous robot, implemented in C++. The purpose of this module is to detect key features on the track, including whether the goal (gold coin) is found, if the robot is currently following the path, and whether the start line has been detected. I worked specifically on developing and integrating the infrared sensors, ensuring proper communication with the hardware and accurate analog readings. This involved assigning the correct GPIO pins, reading voltage levels, and fine-tuning detection thresholds based on real-world testing to ensure the system functions reliably under different conditions. The design presented in this report is supported by clear visual documentation using PlantUML, which includes both a System Context Diagram and a Class Diagram that reflect the structure and functionality of the infrared sensor module.

## 2. System Context Diagram

```plantuml
skinparam defaultTextAlignment center
scale 250 height
storage "\nCar's\nIR Sensors\n" as Car_IR_Sensors #white;line.dashed;line:darkgrey;
Rectangle "Raspberry Pi Pico" as Pico
Rectangle "IR Sensor" as IR

Pico -down-> Car_IR_Sensors: readVoltage()\nisPathDetected()\nisGoalDetected()\nisStartLineDetected()
Car_IR_Sensors --> Pico: float / bool / bool / bool

Car_IR_Sensors --> IR: read ADC pins
IR -right-> Car_IR_Sensors: float voltage
```
Explanation:
This diagram illustrates how the Raspberry Pi Pico communicates with the infrared sensor system. The Pico calls four key functions to check sensor voltage and detect track features, receiving corresponding data types in return. The Car_IR_Sensors component manages the analog reading process by interacting with the IR Sensor hardware through ADC pins, abstracting the sensor complexity from the Pico for simplified system interaction.

Figure 1. The Main system context diagram showing how the Raspberry Pi Pico interacts with the IR sensor system.

## 3. Class Diagram

```plantuml
class IRSensor  {
    - uint SENSOR_PIN[3] = {26, 27, 28}
    + IRSensor()
    + IRSensor(pins: uint[3])
    + setupSensor()
    + readVoltage() : float
    + isPathDetected() : bool
    + isGoalDetected() : bool
    + isStartLineDetected() : bool
    + test_infrared()
    + delay_ms(xms: UDOUBLE) : bool
}
```

Figure 2. The class diagram of the IRSensor module showing internal structure and public methods.

## 4. Conclusion

While designing the IR sensor system, I learned a lot about organizing and managing sensor data in a clear and efficient way. By putting all the sensor logic inside one class, it became much easier for the Raspberry Pi Pico to use the sensors without needing to deal with each one separately. This made the code cleaner and easier to work with. I also realized how important it is to test and adjust the voltage thresholds, since different lighting or surface colors can affect the readings. The hardware also had some limits — I could only use specific pins for analog input — so I had to be careful about how I connected the sensors. Overall, this project helped me better understand how to design a sensor system that’s easy to use, test, and improve.
