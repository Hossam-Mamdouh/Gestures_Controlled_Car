#ifndef MAIN_H
#define MAIN_H

// Include necessary libraries
#include <Arduino.h>        // Include Arduino core library
#include <SoftwareSerial.h> // Include SoftwareSerial library

// Pin definitions
#define LED 12        // LED pin to indicate Forward/Backward movement
#define echoPin A1    // Ultrasonic Sensor pins echoPin
#define trigPin A0    // Ultrasonic Sensor pins trigPin

#define MAX_DIS 35    // Maximum distance to detect obstacle in cm

#define IN1 5         // Connect Motor A PWM pin 5 on Arduino UNO
#define IN2 7         // Connect Motor A PWM pin 7 on Arduino UNO
#define ENA 6         // Connect Motor A PWM pin 6 on Arduino UNO

#define IN3 8         // Connect Motor B PWM pin 8 on Arduino UNO
#define IN4 10        // Connect Motor B PWM pin 10 on Arduino UNO
#define ENB 9         // Connect Motor B PWM pin 9 on Arduino UNO
 
#define MAX_SPEED 255 // Maximum speed for motors

// Global variables declarations
extern SoftwareSerial RF;        // Software serial for RF module
extern long duration;            // Variable for the duration of sound wave travel
extern int distance;             // Variable for the distance measurement
extern bool back;                // To check if the last command was backward

// Function prototypes
void Emergency_SMS_HR(void);     // Emergency SMS for High Heart Rate
void Emergency_SMS_O2(void);     // Emergency SMS for Low O2 level
void SMS_ALERT();                // Generic emergency SMS function

// Motor control functions
void FD();  // Forward
void BK();  // Backward
void ST();  // Stop
void RT();  // Right turn
void LT();  // Left turn
void TT();  // Turn stop

bool dis(); // Distance measurement

#endif // MAIN_H