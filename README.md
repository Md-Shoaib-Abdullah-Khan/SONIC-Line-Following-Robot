
# SONIC - Line Following Robot (LFR)

SONIC is an autonomous Line Following Robot (LFR) project developed to follow a predefined path using sensors. This project includes multiple branches with different updates, such as adding PID control and surface adaptations to enhance the robot's tracking accuracy and stability.

![SONIC Bot](demo.jpg) 

## Project Structure

The project consists of the following branches:

- **Main**: The primary branch containing the latest updates and bug fixes.
- **lfr_code_without_pid**: An initial version of the line-following code, not implementing PID control.
- **lfr_test_code**: A branch dedicated to testing different functionalities and adjustments.
- **pid_basic_IR**: A version with PID control and IR sensor integration for smoother and more responsive movement along the line.

## Features

- **PID Control**: Implements PID (Proportional, Integral, Derivative) control for precise tracking and smoother motion.
- **IR Sensors**: Utilizes IR sensors to detect the line and adjust the robot's direction accordingly.
- **Surface Adaptation**: Optimized for various surfaces to ensure reliable tracking in different environments.

## Getting Started

To clone the project and work with the code, follow these steps:

1. Clone the repository:
    ```bash
    git clone https://github.com/Md-Shoaib-Abdullah-Khan/SONIC-Line-Following-Robot
    cd SONIC-Line-Following-Robot
    ```

2. Checkout any branch to explore different functionalities:
    ```bash
    git checkout branch_name
    ```

## Usage

1. Upload the code to the microcontroller board.
2. Adjust PID values (if using the `pid_basic_IR` branch) to optimize tracking based on the surface type.
3. Place the robot on the line track and watch SONIC follow the line autonomously.

## Folder Details

- **Main**: The primary working branch with the most recent and stable version of SONIC's code.
- **lfr_code_without_pid**: Provides basic line-following functionality without PID control, ideal for simple tracks.
- **lfr_test_code**: Includes experimental code snippets for testing various features.
- **pid_basic_IR**: Incorporates PID control along with IR sensor adjustments for enhanced line-following capability.

