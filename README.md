# 🌃 ADAPTIVE STREETLIGHT SYSTEM

### Intelligent Streetlight Automation Using LPC2148 ARM7

<p align="center">
  <b>Embedded Systems | Embedded C | ARM7 Microcontroller | Peripheral Interfacing</b>
</p>

---

## 📌 1. Project Overview

The **Adaptive Streetlight System** is an embedded system designed to automate streetlight operation based on real-time scheduling and surrounding light intensity.

The system uses the LPC2148 ARM7 microcontroller, a Real-Time Clock (RTC), and an LDR sensor to control streetlight operation intelligently.

Users can configure streetlight ON/OFF timings and the LDR threshold through a keypad. A 16×2 LCD displays real-time information, sensor readings and streetlight status.

The primary objective is to provide an automated lighting solution that operates according to predefined time schedules and ambient light conditions, reducing unnecessary streetlight operation.

## 🎯 2. Project Objectives

- Automate streetlight operation using RTC scheduling.
- Monitor ambient light intensity using an LDR sensor.
- Convert analog sensor signals into digital values using ADC.
- Allow users to configure operating timings through a keypad.
- Display real-time information through an LCD.
- Implement automatic streetlight control based on time and light intensity.
- Develop a modular and structured Embedded C application.
- Reduce unnecessary streetlight operation.

## ✨ 3. Key Features

- RTC-based streetlight scheduling.
- Automatic light control using LDR intensity.
- User-configurable ON and OFF timings.
- Adjustable LDR threshold.
- RTC time configuration through keypad.
- LCD display for time, date, ADC reading and bulb status.
- Buzzer feedback for user operations and invalid inputs.
- External interrupt-based configuration menu request.
- Support for overnight scheduling.
- Modular Embedded C programming.

## 🧠 4. System Architecture

The LPC2148 acts as the central controller and coordinates the input, processing and output sections.

### Input Section
- LDR sensor
- Real-Time Clock
- Matrix keypad
- External interrupt input

### Processing Section
- LPC2148 ARM7 microcontroller
- ADC peripheral
- RTC peripheral
- Embedded C control logic

### Output Section
- 16×2 LCD
- Streetlight LED output
- Buzzer

**System Architecture Diagram:** To be added in the `docs/` folder.

## ⚙️ 5. Working Principle

The system operates using two main conditions:

1. The RTC checks whether the current time falls within the user-configured streetlight operating schedule.
2. The ADC reads the LDR sensor value and compares it with the configured threshold.

The streetlight turns ON only when both conditions are satisfied.

### Streetlight ON Condition

`Schedule Active AND ADC Value >= LDR Threshold`

Otherwise, the streetlight remains OFF.

The system continuously monitors the RTC and LDR readings to update the streetlight output.

## 🔄 6. System Operation

1. Initialize the LPC2148 peripherals.
2. Initialize LCD, RTC, ADC, keypad and buzzer.
3. Read the current RTC time.
4. Check whether the user has requested the configuration menu.
5. Allow configuration of RTC time, streetlight ON/OFF timings and LDR threshold.
6. Check the RTC schedule in automatic mode.
7. Read the LDR value through ADC.
8. Compare the ADC reading with the configured threshold.
9. Control the streetlight output.
10. Display system information on the LCD and repeat continuously.

## 🛠️ 7. Hardware Requirements

| Component | Purpose |
|---|---|
| LPC2148 ARM7 Development Board | Main controller |
| LDR Sensor | Ambient light detection |
| RTC | Real-time clock and scheduling |
| 32.768 kHz Crystal | RTC clock source |
| 16×2 LCD | System information display |
| 4×4 Matrix Keypad | User configuration and numeric input |
| Buzzer | Audio feedback |
| On-board LED | Streetlight output indication |
| Power Supply | Supplies power to the development board |
| Connecting Wires | Hardware interfacing |

## 💻 8. Software Requirements

- **Keil µVision IDE** – Embedded C development and compilation.
- **LPC2148 Device Support** – Microcontroller target configuration.
- **Embedded C** – Application programming.
- **Flash Magic** – Programming the microcontroller.
- **Proteus Design Suite** – Circuit simulation and module testing, where applicable.
- **LPC2148 Peripheral Header and Source Files** – Hardware register and peripheral interfacing.

## 🔌 9. Hardware Connections

| Signal | LPC2148 Pin |
|---|---|
| LDR Analog Output | P0.28 / AD0.1 |
| Streetlight Output | P0.0 |
| External Interrupt | P0.1 / EINT0 |
| Buzzer Control | P1.24 |
| LCD Data Lines D0–D7 | P0.8–P0.15 |
| LCD RS | P0.16 |
| LCD RW | P0.17 |
| LCD EN | P0.18 |
| Keypad Rows | P1.16–P1.19 |
| Keypad Columns | P1.20–P1.23 |

Refer to the `hardware/` folder for detailed connection information and circuit diagrams.

## 🧩 10. Project Development Approach

The project was developed using a structured, module-by-module approach instead of integrating all peripherals at once.

### Phase 1: Project Planning

- Identified the project requirements and expected functionality.
- Selected LPC2148 ARM7 as the main controller.
- Identified the required hardware peripherals.
- Divided the application into independent modules.
- Planned the input, processing and output sections.

### Phase 2: Individual Module Development

The project was divided into smaller functional modules:

- LCD interfacing
- RTC interfacing
- ADC and LDR interfacing
- Keypad interfacing
- Buzzer control
- External interrupt handling
- Streetlight output control

Each module was developed and checked individually.

### Phase 3: Module-Wise Simulation and Testing

- Tested individual peripheral functionality in simulation before integration.
- Verified LCD display operations.
- Checked RTC initialization and time/date handling.
- Tested ADC reading and LDR response.
- Verified keypad input and buzzer operation.
- Checked the output control logic.

This approach helped identify problems at the module level before combining the complete application.

### Phase 4: Software Integration

- Combined the individually developed modules.
- Organized application code into separate source and header files.
- Integrated RTC scheduling with ADC-based light detection.
- Implemented keypad-based configuration.
- Integrated LCD status display and buzzer feedback.
- Checked interactions between the different peripherals.

### Phase 5: Hardware Implementation

- Transferred the integrated application to the LPC2148 development board.
- Connected the required peripherals.
- Checked the hardware connections and power supply.
- Observed the LCD, sensor readings and streetlight output during testing.

## 🔧 11. Challenges and Problem-Solving Approach

During embedded system development, individual peripherals may work independently but require additional attention when integrated into one application.

The following areas were addressed through a structured debugging and testing approach.

| Development Challenge | Approach / Solution |
|---|---|
| Managing multiple peripherals | Divided the application into independent modules and tested them individually. |
| Identifying peripheral configuration issues | Verified peripheral initialization and pin configurations before integration. |
| ADC and LDR integration | Configured ADC0 Channel 1 and checked sensor readings against the threshold. |
| RTC scheduling | Implemented time-based ON/OFF conditions, including overnight scheduling. |
| LCD display management | Organized display updates to present time, date, sensor readings and output status. |
| Keypad integration | Developed separate keypad input handling for configuration operations. |
| Module integration | Combined the individual source and header files systematically and checked their interactions. |
| Debugging the complete application | Used module-wise testing and step-by-step verification to isolate problems. |

### My Development Strategy

Rather than depending on a single large program, I followed a systematic development process:

1. Planned the complete project.
2. Divided the project into smaller modules.
3. Developed and tested each module independently.
4. Used simulation to verify individual peripheral operations.
5. Integrated the tested modules gradually.
6. Checked the complete application on the development board.
7. Debugged issues by isolating the relevant module and verifying its operation.

This approach made the development and debugging process more organized and manageable.

## 🚀 12. Build and Execution Instructions

### Step 1: Hardware Setup

- Connect the LPC2148 development board with the required peripherals.
- Connect the LDR, LCD, keypad and buzzer according to the hardware documentation.
- Ensure proper power supply and common ground.

### Step 2: Software Setup

- Install Keil µVision with LPC2148 device support.
- Open the project source files.
- Add the required `.c` and `.h` files to the Keil project.
- Select LPC2148 as the target microcontroller.

### Step 3: Compile the Program

- Build the project in Keil µVision.
- Resolve any compilation errors.
- Generate the HEX file.

### Step 4: Flash the Microcontroller

- Connect the LPC2148 board using the supported programming interface.
- Configure the board for programming mode.
- Open Flash Magic and select the appropriate LPC2148 device.
- Load and program the generated HEX file.

### Step 5: Execute the Project

- Switch the development board to execution mode.
- Reset the board.
- Observe the LCD output.
- Check RTC time and date.
- Test LDR response under different lighting conditions.
- Test keypad configuration and scheduled streetlight operation.

## 🧪 13. Testing and Validation

The following test cases are considered for system validation:

| Test Case | Expected Behaviour |
|---|---|
| Schedule active and ADC value above threshold | Streetlight ON |
| Schedule active and ADC value below threshold | Streetlight OFF |
| Schedule inactive | Streetlight OFF |
| Different ambient light conditions | ADC readings change accordingly |
| Keypad configuration | User input is accepted and processed |
| RTC time editing | Updated time is reflected by the RTC |
| Overnight schedule | Streetlight operates across midnight according to the configured schedule |
| Streetlight output control | LED responds to the automatic control logic |
| [images](images/) | Hardware setup, simulation screenshots and hardware testing results |

## 📸 14. Project Demonstration and Simulation

Project photographs and visual evidence are organized in the `images/` folder.

This section will include:

- Complete hardware setup.
- LPC2148 development board.
- Peripheral connections.
- LCD output photographs.
- Simulation screenshots.
- Testing and demonstration photographs.

Project demonstration video will be added to the `videos/` folder.
## Hardware Demonstration
[▶️ Watch Adaptive Streetlight System – Project Demo](demonstartion_video.mp4)


## 📁 15. Repository Contents

| Folder / File | Description |
|---|---|
| [source_code](source_code/) | Embedded C application and peripheral driver files |
| [hardware](hardware/) | Hardware connections, component details and circuit diagrams |
| [docs](docs/) | Project abstract, working principle, user guide and testing documentation |
| [images](images/) | Hardware setup, simulation screenshots and hardware testing results |
| [videos](videos/) | Project demonstration video |
| [README.md](README.md) | Project overview, features, working principle and implementation details |
## 📁 Project Repository Structure

```text
ADAPTIVE_STREETLIGHT_SYSTEM/
│
├── README.md
│
├── source_code/
│   ├── Application Files (.c)
│   ├── Peripheral Driver Files (.c)
│   └── Header Files (.h)
│
├── hardware/
│   ├── README.md
│   ├── component_details.md
│   ├── hardware_connections.md
│   ├── pin_connections.png
│   └── circuit_diagram.png
│
├── docs/
│   ├── README.md
│   ├── project_abstract.md
│   ├── working_principle.md
│   ├── user_guide.md
│   └── testing_and_results.md
│
├── images/
│   ├── README.md
│   ├── hardware_setup.jpeg
│   ├── simulation_screenshots.jpeg
│   ├── System Startup and Live Monitoring.jpeg
│   ├── Streetlight ON_OFF Time Configuration.jpeg
│   ├── RTC Time Configuration.jpeg
│   └── LDR Threshold Configuration.jpeg
│
└── videos/
    └── README.md
```

Refer to the respective folders for source code, hardware connections, project documentation, simulation screenshots, hardware photographs, and demonstration videos.
Refer to the respective folders for source code, hardware connections, project documentation, simulation screenshots, hardware photographs and demonstration videos.

## 🔮 16. Future Improvements

- Wireless monitoring and control.
- IoT-based remote monitoring.
- Energy consumption monitoring.
- Multiple streetlight node management.
- Automatic fault detection.
- Remote configuration and monitoring through a web or mobile application.

## 📚 17. Learning Outcomes

Through this project, I gained practical experience in:

- ARM7 microcontroller programming.
- Embedded C and modular programming.
- ADC interfacing and analog sensor reading.
- RTC interfacing and time-based control.
- LCD and keypad interfacing.
- GPIO configuration and output control.
- Interrupt handling.
- Hardware and software integration.
- Module-wise simulation and debugging.
- Structured embedded application development.

---

<p align="center">
  <b>Designed and developed as an Embedded Systems Project.</b>
  <br>
  <i>Adaptive Streetlight System using LPC2148 ARM7</i>
</p>
