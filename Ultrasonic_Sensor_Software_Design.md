---
title: Ultrasonic Sensor Software Design
author: Hoang Nguyen
email: 566422@student.saxion.nl
date: june 2025
---

## 1. System context diagram
The system consist of 3 Ultrasonic Sensors, managed by a big class, which responsible to receiving order from the Pico and return measurements.


<center style="text-align: center; margin-bottom:20px">

```plantuml
skinparam defaultTextAlignment center
scale 250 height
storage "\nCar's\nUltrasonic Sensors\n" as Car_Sensors #white;line.dashed;line:darkgrey;
Rectangle "Raspberry Pi Pico" as Pico
Rectangle "Ultrasonic Sensor" as Sensor
Pico -down-> Car_Sensors: read_all()
Car_Sensors --> Pico: distances (float, float, float)
Car_Sensors --> Sensor:. left/right/front.readSensor()
Sensor -right-> Car_Sensors: float (in cm)  .
```

<figcaption>Figure 1. The Main context diagram.</figcaption>
</center>

## 2. Class diagram


<center style="text-align: center; margin-bottom:20px">

```plantuml

struct distances   {
    float left
    float right
    float front
}

class USSensor  {
    + setupSensor()
    + readSensor() : float
}

class Car_Sensors  {
    - USSensor left_
    - USSensor right_
    - USSensor front_
    + read_all() : distances
}

Car_Sensors *-left- USSensor : consists of\n<<composition>>
distances -- Car_Sensors
```
<figcaption> Figure 2. Class diagram</figcaption>
</center>