High Level Design

The high-level design gives an overview of the robot car as a complete system. It shows the main hardware components that make up the robot car and describes the general capabilities that the car is able to perform. This High Level Design focuses on what the car can do and what parts are responsible for doing it.
Main components:
1)	The physical frame
It holds and support all the other parts.
2)	Wheels
Allow the robot car to move in different direction (forward, backward, and sides).
3)	Motor driver
Controls the Motor based on commands from a controller.
4)	Power supply
Provides electrical power to the motors.
5)	Sensors
Prevent the motor car from hitting the walls.
6)	Main Controller - ESP32
Reads data from the ultrasonic sensor and makes decisions to stop the motor if an obstacle is detected.
7)	Ultrasonic sensor
Detects the distance between the car and any obstacles or wall directly ahead.
8)	Camera – ESP32-CAM (optional)
Uses simple computer vision to visually detect walls ahead.
9)	IR Sensor: ITR20001 Reflective IR Module
Enable the autonomous car to detect the treasure and track a line.

Capabilities of the Robot Car:
The robot car is able to move forward, backwards, and both sides. It also moves from the starting point to the destination point without hitting any walls. Continuously monitor the distance in front of the car using the ultrasonic sensor. If the sensor detects an object within a specific range, it sends a signal to the main controller to stop the motor. The car has an IR sensor at the bottom of the car to detect a unique surface or a specific marker (treasure).

1)	Driving Forward
2)	Steering left and right
3)	Ensure the car doesn’t crash into walls
4)	Constantly checking the environment 
5)	As the IR sensor passes over the white circle, the reflected infrared light increases and the sensor triggers the car to stop.
6)	Stop safely

LOW LEVEL DESIGN – IR Sensor (ITR20001)

Component Overview:
•	Sensor Name: ITR20001 Reflective Infrared Sensor Module
•	Type: Bottom-mounted reflective sensor
•	Purpose: Line tracking and treasure detection
Working Principle:
•	The sensor emits infrared light toward the surface below.
•	It detects the amount of reflected light:
-	Dark surfaces (e.g., dark grey line) absorb more IR  LOW signal
-	Light surfaces (e.g., white floor or gold circle) reflect more IR  HIGH signal
Behavior Logic:
The path is dark and the goal is light:
LOW SIGNAL (black path)  car follows the path.
HIGH SIGNAL (gold circle)  car stops (goal found).
Wiring Overview:
Power: The sensor is powered by the ESP32 (VCC and GND).
Signal Output: The OUT pin sends a digital signal to the ESP32’s GPIO pin.
The ESP32 interprets this signal and reacts based on programmed logic.
Benefits of Using ITR20001:
•	Fast response time.
•	High accuracy in short range surface.
•	Simple combination with microcontrollers like ESP32.
