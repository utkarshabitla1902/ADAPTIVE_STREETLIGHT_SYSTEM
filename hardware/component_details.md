
# ⚙️ Hardware Components & Working

## 🌟 1. Introduction

The Adaptive Streetlight System combines embedded control, light sensing and real-time scheduling to automate streetlight operation.

The system uses the **LPC2148 ARM7 microcontroller** as its central processing unit. It receives environmental information from an LDR sensor, processes the analog signal through its ADC, checks the internal RTC schedule and controls the streetlight accordingly.

Each hardware component has a specific role in making the system intelligent, user-configurable and automatic.

---

## 🧠 2. LPC2148 ARM7 Microcontroller

**The Brain of the System**

The LPC2148 is a 32-bit ARM7-based microcontroller from NXP. It coordinates all the operations of the streetlight system.

**Main responsibilities:**
- Reads the LDR sensor value through ADC.
- Maintains time and date using its internal RTC.
- Accepts configuration inputs from the keypad.
- Controls the LCD display and buzzer.
- Makes decisions for automatic streetlight operation.

**Why is it used?**

It provides integrated peripherals such as GPIO, ADC, RTC and interrupt support, making it suitable for embedded control applications.

---

## 🌗 3. LDR Sensor (Light Dependent Resistor)

**The Eye of the System**

An LDR is a light-sensitive resistor whose resistance changes according to the intensity of light falling on it.

**Working principle:**
- In bright light, its resistance decreases.
- In darkness, its resistance increases.
- This change produces a corresponding analog voltage in the sensor circuit.

The LPC2148 reads this voltage through its ADC to determine the surrounding light condition.

**Role in our project:** Detects ambient light so that streetlight operation can respond to environmental conditions.

---

## 🔄 4. ADC (Analog-to-Digital Converter)

**Connecting the Analog World to the Digital Controller**

The LPC2148 has an in-built (on-chip) 10-bit ADC, so no external ADC IC is required for converting the LDR's analog voltage into a digital value.

The LDR produces an analog voltage, whereas the microcontroller processes digital values.

The ADC converts the analog input into a digital value.

**In our project:**
- ADC0 Channel 1 is used.
- LDR analog input is connected to P0.28 (AD0.1).
- The ADC provides a 10-bit digital result.
- The resulting value is compared with the user-configured LDR threshold.

**Why is it required?**

The microcontroller cannot directly process the analog voltage as a digital number. The ADC makes sensor-based decision-making possible.

---

## ⏰ 5. Internal RTC (Real-Time Clock)

**The Timekeeper of the System**

The LPC2148 contains an internal Real-Time Clock peripheral that maintains the current time and date.

**In our project, the RTC is used to:**
- Maintain current time and date.
- Set streetlight ON and OFF timings.
- Check whether the current time is within the configured schedule.
- Support automatic operation, including overnight schedules.

The RTC uses a 32.768 kHz external crystal for its clock reference.

**Why is it required?**

It allows the streetlight to operate according to a predefined time schedule without requiring manual switching every day.

---

## 🖥️ 6. 16 × 2 LCD Display

**The Communication Interface**

The LCD is used to display information and communicate the system status to the user.

**It displays:**
- Current time and date.
- LDR ADC reading.
- Streetlight ON/OFF status.
- Configuration menu options.
- Saved, cancelled and invalid input messages.

**Why is it used?**

It makes the system user-friendly and allows the user to monitor its operation without connecting a computer.

---

## 🔢 7. 4 × 4 Matrix Keypad

**The User Input Interface**

The keypad provides a simple way to interact with the streetlight system.

It consists of four rows and four columns, providing 16 keys.

**In our project, it allows the user to:**
- Set streetlight ON time.
- Set streetlight OFF time.
- Adjust the LDR threshold.
- Configure RTC time and date.
- Navigate through configuration menus.
- Save or cancel settings.

**Working principle:**

The microcontroller scans the keypad rows and columns to identify which key has been pressed.

---

## 🔔 8. Buzzer

**The Audio Feedback Unit**

The buzzer provides audible feedback during user interaction.

**In our project, it is used to:**
- Indicate keypad operations.
- Provide feedback during configuration.

It helps make the user interface more interactive.

---

## 💡 9. Streetlight Output

**The Controlled Load**

The streetlight is the output of the complete control system.

The LPC2148 controls this output according to two conditions:

1. The current RTC time must be within the configured ON/OFF schedule.
2. The LDR ADC reading must satisfy the configured threshold condition.

When the required conditions are satisfied, the controller switches the streetlight ON. Otherwise, it switches it OFF.

---

## 🔗 10. How All Components Work Together

The complete operation follows this sequence:

1. The LDR senses the surrounding light intensity.
2. The ADC converts the analog voltage into a digital value.
3. The LPC2148 reads the RTC time and checks the configured schedule.
4. The controller compares the ADC reading with the LDR threshold.
5. Based on both conditions, the controller operates the streetlight output.
6. The LCD displays system information and status.
7. The keypad allows the user to modify settings, while the buzzer provides audible feedback.

---

## 🎯 11. Key Takeaway

The project integrates sensing, real-time scheduling, embedded processing and user interaction into one automated streetlight control system.

**LDR + ADC = Light Detection**

**RTC = Time-Based Scheduling**

**LPC2148 = Decision Making**

**Keypad + LCD = User Interaction**

**Streetlight Output = Automatic Control**
