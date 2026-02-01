#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>                         // Include the Arduino core library
#include <SoftwareSerial.h>                  // Include the SoftwareSerial library
#include <Wire.h>                            // Include the Wire library
#include <LiquidCrystal_I2C.h>               // Include the LiquidCrystal I2C library
#include <SparkFun_Bio_Sensor_Hub_Library.h> // Include the SparkFun Bio Sensor Hub library

// Alarm level definitions
#define Oxygen_Alarm_Level    90   // Oxygen level threshold
#define BPM_Alarm_Level       100  // Heart rate threshold 

#define DEBUG true // Set to true to enable debug messages

// Angle thresholds for movement detection
#define ANGLE_MAX 550  // Maximum angle threshold
#define ANGLE_MIN 450  // Minimum angle threshold

// Analog pin definitions
#define X A0  // X-axis pin as analog pin A0
#define Y A1  // Y-axis pin as analog pin A1
#define Z A2  // Z-axis pin as analog pin A2

// Global objects
extern SparkFun_Bio_Sensor_Hub bioHub; // Bio Sensor Hub object
extern bioData body;                   // Object to hold the sensor data
extern SoftwareSerial RF;              // RX, TX pins for SoftwareSerial
extern LiquidCrystal_I2C lcd;          // LCD I2C object

// Global variables
extern int pb;          // Previous pulse/heart rate value
extern int ox;          // Previous oxygen value
extern bool flagSMS;    // Flag for SMS functionality

// Function prototypes
void directions(int x, int y); // Function to determine movement direction based on X and Y axis
#endif // MAIN_H