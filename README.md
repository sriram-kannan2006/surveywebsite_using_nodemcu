# ESP8266 Portfolio + Survey Web Server

## Project Overview

This project demonstrates a complete IoT-based web system using ESP8266 (NodeMCU).

The device hosts a web server that includes:

- Login Authentication
- Portfolio Page
- Structured Survey Form
- SoftAP WiFi Hosting
- HTTP Client-Server Communication

The ESP8266 acts as a standalone web server without requiring internet access.

---

## Features

### 1. Login System
- Username: `admin`
- Password: `1234`
- Session-based access control
- Redirects unauthorized users to login page

### 2. Portfolio Page
- Displays developer profile
- Navigation to survey form
- Protected route

### 3. Survey Form
- Collects:
  - Personal Information
  - Education
  - Occupation
  - Medical History
- Uses semantic HTML form elements
- Displays submission response

---

## Concepts Used

- HTTP Protocol
- Client-Server Model
- Soft Access Point (WiFi.softAP)
- ESP8266WebServer library
- POST request handling
- Route protection
- Embedded HTML (RawLiteral)

---

## Hardware Requirements

- NodeMCU ESP8266
- USB Cable
- Computer with Arduino IDE

---

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- Libraries:
  - ESP8266WiFi
  - ESP8266WebServer

---

## How to Run

1. Install ESP8266 board in Arduino IDE.
2. Open the `.ino` file.
3. Select:
   - Board: NodeMCU 1.0 (ESP-12E Module)
   - Correct COM Port
4. Upload the code.
5. Connect to WiFi:
   - SSID: `RAM_Server`
   - Password: `12345678`
6. Open browser:
