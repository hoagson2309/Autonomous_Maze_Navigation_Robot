Research
IR Sensor

What is an Infrared sensor (IR)?
An IR sensor is an electronic device that emits and detects infrared light to sense surface characteristics below it. It typically contains:
•	An IR LED that sends invisible infrared light downward.
•	A photodiode or phototransistor that detects how much light is reflected back.
Different floor surfaces (dark vs. light) reflect infrared light differently, allowing the sensor to distinguish between them.

The purpose of the IR sensor:
1)	Line Tracking
the IR sensor helps the robot follow a predefined path (e.g., black line on a white surface).
2)	Treasure/Goal Detection
When the car reaches a specific marker (e.g., a white circle), the IR sensor detects the unique surface and triggers a stop or alert. This acts as the maze’s end point or goal.
3)	(Optional) Cliff or Edge Detection
If the car operates on a raised surface, the sensor can detect when there's no surface below, preventing it from falling.

Case for the IR sensor:
Scenario: 
The robot is navigating the maze. At the end, there is a white circle on the floor representing the treasure.
Behavior:
•	As the IR sensor passes over the white circle, the reflected infrared light increases.
•	The sensor triggers the car to Stop.

Types of IR sensors:
•	TCRT5000
•	KY-033 Line Tracking Module
•	QRE1113GR
