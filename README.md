# Project Overview
This project is an Arduino-based autonomous Line Following Robot with Obstacle Detection. The robot follows a predefined black line using IR sensors. It also uses an ultrasonic sensor to detect obstacles in its path.

When an obstacle is detected, the robot automatically stops and waits until the path becomes clear. Once the obstacle is removed, the robot resumes following the line from where it stopped.

# Main Components Used
Arduino UNO R3: Main controller that processes sensor readings and controls the robot.
L298N Motor Driver: Controls the speed and direction of the DC motors.
4 DC Gear Motors: Provide movement to the robot.
2 IR Sensors: Detect the black line for line-following navigation.
HC-SR04 Ultrasonic Sensor: Detects obstacles by measuring the distance ahead.
18650 Batteries: Supply power to the robot.
Buck Converter: Regulates voltage for the required components.
Robot Chassis and Wheels: Provide the physical structure and movement.


# How It Works

The two IR sensors continuously detect the black line on the surface.
The Arduino processes their readings and controls the motors through the L298N motor driver.
Meanwhile, the ultrasonic sensor continuously checks the distance ahead for obstacles.
If an obstacle is detected within the predefined safety distance, the robot stops.
The robot remains stopped and repeatedly checks the distance until the obstacle is removed.
Once the path is clear, the robot automatically resumes line following.

# Project Demonstration

https://github.com/user-attachments/assets/f6a0642e-124c-4b56-ad17-38c575e64954
