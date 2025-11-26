# IoT-Based Automated Smart Parking System

An **IoT-based Automated Smart Parking System** designed to detect vehicles, control parking gates automatically, recognize license plates using computer vision, extract license numbers, and store all parking activity into a MySQL database.

The system integrates **Arduino-based embedded control**, **Python-based license plate recognition**, and **database-driven parking management**, forming a complete automated parking workflow.

## 1. Project Overview

In busy urban areas, traditional parking systems suffer from several limitations:

- Manual gate operation slows down traffic flow  
- Parking availability tracking is often inaccurate  
- Entry/exit times are recorded manually  
- Billing or payment calculation becomes inconsistent  

To address these shortcomings, this project implements an **automated IoT-based parking management workflow** where:

- Vehicles are detected automatically via sensors  
- The gate opens/closes using a servo motor  
- A Python backend captures vehicle images, recognizes license plates, extracts numbers, and stores them in MySQL  
- Parking duration and payment are calculated automatically  
- LCD and LEDs provide immediate feedback to the user  

This system showcases **embedded control**, **IoT/data-layer integration**, and **computer vision automation** working together in a unified solution.

## 2. Key Features

- **Automatic Vehicle Detection**
  - IR sensors detect vehicle arrival at entry and exit  
  - Arduino performs real-time gate logic and space counting  

- **Automated Gate Operation**
  - Servo barrier opens/closes based on sensor input  
  - LCD displays messages (like “Welcome”, “Bye Bye”) and available spaces  
  - LEDs indicate availability (Green), transition (Orange), or full (Red)

- **License Plate Recognition (Python + EasyOCR)**
  - IP Webcam provides real-time vehicle image  
  - Python extracts license number  
  - Entry/Exit times stored in MySQL  
  - Duration & payment calculated automatically  

- **Database-Backed Parking Management**
  - Stores:
    - License number  
    - Entry & exit timestamps  
    - Parking duration  
    - Payment amount  

## 3. System Architecture

![System Architecture](figures/system_architecture.png)

Arduino handles **hardware control**, while Python handles **license plate recognition, number extraction, and database operations**.

## 4. Hardware Setup

### 4.1 Arduino & Electronics

- **Arduino Uno** (main microcontroller)  
- **IR Sensors** (Entry & Exit detection)  
- **Servo Motor** (gate barrier control)  
- **16x2 I²C LCD** (parking status display)  
- **LED Indicators**  
  - Green → Entry allowed  
  - Red → Full  
  - Orange → Transition / Gate closing  

### Example Hardware Views

![Top View](figures/top_view.png)

![Side View](figures/side_view.png)

## 5. Software Components

### 5.1 Arduino Firmware  
Controls sensors, gate, LCD, LEDs and communicates with Python via serial.

![Arduino Script](figures/arduino_script.png)

### 5.2 Python Backend  
**Number Plate Recognition, Number Extraction & Database Logic**

Handles:

- Serial communication with Arduino  
- Image capture via IP Webcam  
- License extraction using **OpenCV + EasyOCR**  
- Database write/update operations (MySQL Connector)

![Python Script](figures/python_script.png)

### 5.3 Database Layer (MySQL)

Database: `smart_parking`  
Table: `parking`

Columns include:

- `license_plate`  
- `entry_time`  
- `exit_time`  
- `duration`  
- `payment`  

![MySQL Database Structure](figures/mysql_database_structure.png)

## 6. System Behavior

### 6.1 Entry Workflow

1. A vehicle approaches the entry gate  
2. IR sensor detects the vehicle  
3. Arduino checks available slots  
4. If space is available:
   - Gate opens via servo  
   - LCD shows “Welcome” + updated space count  
   - Arduino sends “Car In.” to Python backend  
   - Python captures an image, extracts license number, saves entry_time in MySQL  
5. Gate closes once vehicle passes second IR sensor

### 6.2 Exit Workflow

1. Vehicle approaches exit  
2. IR sensor detects outgoing car  
3. Arduino:
   - Opens gate  
   - Increases available space count  
   - Sends “Car Out.” to Python  
4. Python:
   - Captures/recognizes plate  
   - Updates exit_time in database  
   - Calculates duration & payment  
5. Gate closes again after vehicle passes

## 7. Usage

### Hardware
- Upload Arduino sketch  
- Connect IR sensors, LEDs, servo motor, LCD  

### Software
- Start MySQL server  
- Configure Python:
  - SERIAL_PORT  
  - CAMERA_URL  
  - MySQL credentials  
- Run Python script  
- Power Arduino and test car entry/exit  

## 8. Discussion & Limitations

Observed during testing:

- Light variations affected image clarity  
- Sensor sensitivity required tuning  
- Camera placement crucial for accurate recognition  

### Possible improvements:
- Improve sensor calibration  
- Add redundancy sensors  
- RFID-based identification  
- Web dashboard for monitoring  

### For real implementation, further enhancements required:
- Use a **dedicated ANPR/HD camera** for consistent license recognition  
- Higher processing capability for real-time OCR  
- Industrial-grade IR/laser sensors  

## 9. Future Enhancements

- Mobile app booking  
- Online payment integration  
- Cloud-based analytics  
- Multi-floor management  
- Vehicle guidance sensors  

## 10. Author

**Md. Rifat Aknda**  
AI/ML Engineer • IoT & ML Developer  

GitHub: [rifatmilon](https://github.com/rifatmilon)  
LinkedIn: [Md. Rifat Aknda](https://www.linkedin.com/in/rifatmilon/) 
