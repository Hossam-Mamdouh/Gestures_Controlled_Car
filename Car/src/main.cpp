#include <Arduino.h>        // Include Arduino core library
#include <SoftwareSerial.h> // Include SoftwareSerial library
#include "main.h"           // Include the main header file

SoftwareSerial RF(2, 3);    // Software serial RX, TX for RF module

long duration;              // Variable for the duration of sound wave travel
int distance;               // Variable for the distance measurement
bool back = false;          // To check if the last command was backward

void setup()
{
  pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);  // Sets the echoPin as an Input
  pinMode(LED, OUTPUT);     // Sets the LED pin as an Output
  pinMode(IN1, OUTPUT);     // Sets the IN1 pin as an Output
  pinMode(IN2, OUTPUT);     // Sets the IN2 pin as an Output
  pinMode(IN3, OUTPUT);     // Sets the IN3 pin as an Output
  pinMode(IN4, OUTPUT);     // Sets the IN4 pin as an Output
  pinMode(ENA, OUTPUT);     // Sets the ENA pin as an Output
  pinMode(ENB, OUTPUT);     // Sets the ENB pin as an Output

  Serial.begin(9600);       // Starts the serial communication with the GSM Module
  RF.begin(9600);           // Starts the serial communication with the RF Module
}

void loop()
{
  if (RF.available())        // Check if data is available from RF module
  {
    char c = RF.read();      // Read the incoming character
    switch (c)               // Process the command
    {
      case 'F':              // Forward
        if (dis())           // Check for obstacle
        {
          FD();              // Move Forward
          back = false;      // Update back status
        }
        else                 // Obstacle detected
        {
          ST();              // Stop if obstacle detected
        }
        break;
      case 'B':              // Backward
        BK();                // Move Backward
        back = true;         // Update back status
        break;
      case 'L':              // Left turn
        LT();                // Turn Left
        break;
      case 'R':              // Right turn
        RT();                // Turn Right
        break;
      case 'S':              // Stop
        ST();                // Stop
        break;
      case 'T':              // Turn stop
        TT();                // Stop turning
        break;
      case 'E':              // Emergency alert
        SMS_ALERT();         // Send emergency alert SMS
        break; 
      case 'K':              // Emergency O2 alert
        Emergency_SMS_O2();  // Send O2 alert SMS
        break;
      case 'H':              // Emergency Heart Rate alert
        Emergency_SMS_HR();  // Send Heart Rate alert SMS
        break; 
    }
  }
  if (!dis() && !back)  // If obstacle detected while moving forward
  {
    ST();               // Stop the vehicle
  }
}

/**
@brief Measures distance using ultrasonic sensor
@param None
@return true if distance is greater than MAX_DIS, false otherwise
*/
void Emergency_SMS_HR(void)
{
  Serial.println("AT+CMGF=1");       // Sets the SMS mode to text
  delay(1000);                       // Wait for the command to be processed
  Serial.println();                  // Clear the input buffer

  Serial.print("AT+CMGS=");          // Send the SMS number, To whome message will be send.
  Serial.print("\"+111111111111\""); // Replace with actual phone number
  Serial.println();                  // End of command
  delay(1000);                       // Wait for the command to be processed

  Serial.print("Help me! Heart Rate is too High!!!");
  delay(1000);                       // Wait for the message to be ready
  Serial.println();                  // New line
  Serial.write(26);                  // CTRL+Z key combination to send message
  delay(1000);                       // Wait for the message to be sent
}

/**
@brief Sends an emergency SMS for low O2 level
@param None
@return None
*/  
void Emergency_SMS_O2(void)
{
  Serial.println("AT+CMGF=1");       // Sets the SMS mode to text
  delay(1000);                       // Wait for the command to be processed
  Serial.println();                  // Clear the input buffer

  Serial.print("AT+CMGS=");          // Send the SMS number
  Serial.print("\"+111111111111\""); // Replace with actual phone number
  Serial.println();                  // End of command
  delay(1000);                       // Wait for the command to be processed
  
  Serial.print("Help me! O2 level is too Low!");   // SMS-Message body
  delay(1000);                       // Wait for the message to be ready
  Serial.println();                  // New line
  Serial.write(26);                  // CTRL+Z key combination to send message
  delay(1000);                       // Wait for the message to be sent
}

/**
@brief Sends a generic emergency SMS
@param None
@return None
*/
void SMS_ALERT()
{
  Serial.print("AT+CMGF=1");                 // Sets the SMS mode to text
  delay(1000);                               // Wait for the command to be processed
  Serial.println();                          // Clear the input buffer
  Serial.print("AT+CMGS=\"+111111111111\""); // Send the SMS number
  Serial.println();                          // End of command
  delay(1000);                               // Wait for the command to be processed
  Serial.print("Emergency Call...");         // The text of the message to be sent.
  delay(1000);                               // Wait for the message to be ready
  Serial.write(26);                          // CTRL+Z key combination to send message
  delay(1000);                               // Wait for the message to be sent
}

/** 
@brief Moves the vehicle forward
@param None
@return None
*/
void FD()
{
  digitalWrite(IN3, LOW);      // Set Motor B direction to forward
  digitalWrite(IN4, HIGH);     // Set Motor B direction to forward
  analogWrite(ENB, MAX_SPEED); // Set Motor B speed to maximum
  digitalWrite(LED, HIGH);     // Turn on LED to indicate forward movement
}

/** 
@brief Moves the vehicle backward
@param None
@return None
*/
void BK()
{
  digitalWrite(IN3, HIGH);     // Set Motor B direction to backward
  digitalWrite(IN4, LOW);      // Set Motor B direction to backward
  analogWrite(ENB, MAX_SPEED); // Set Motor B speed to maximum
  digitalWrite(LED, LOW);      // Turn off LED to indicate backward movement
}

/** 
@brief Stops the vehicle
@param None
@return None
*/
void ST()
{
  digitalWrite(IN3, LOW);  // Stop Motor B
  digitalWrite(IN4, LOW);  // Stop Motor B
  analogWrite(ENB, 0);     // Set Motor B speed to zero
  digitalWrite(LED, LOW);  // Turn off LED
}

/**
@brief Turns the vehicle to the right
@param None
@return None
*/
void RT()
{
  digitalWrite(IN1, LOW);        // Set Motor A direction to right turn
  digitalWrite(IN2, HIGH);       // Set Motor A direction to right turn
  analogWrite(ENA, MAX_SPEED);   // Set Motor A speed to maximum
}

/** 
@brief Turns the vehicle to the left
@param None
@return None
*/
void LT()
{
  digitalWrite(IN1, HIGH);      // Set Motor A direction to left turn
  digitalWrite(IN2, LOW);       // Set Motor A direction to left turn
  analogWrite(ENA, MAX_SPEED);  // Set Motor A speed to maximum
}

/** 
@brief Stops the turning of the vehicle
@param None
@return None
*/  
void TT()
{
  digitalWrite(IN1, LOW);       // Stop Motor A
  digitalWrite(IN2, LOW);       // Stop Motor A
  analogWrite(ENA, 0);          // Set Motor A speed to zero
}

/** 
@brief Measures the distance using an ultrasonic sensor
@param None
@return bool - true if distance is greater than MAX_DIS, false otherwise
*/
bool dis()
{
  digitalWrite(trigPin, LOW);        // Clear the trigPin
  delayMicroseconds(2);              // Wait for 2 microseconds
  digitalWrite(trigPin, HIGH);       // Set the trigPin high for 10 microseconds
  delayMicroseconds(10);             // Wait for 10 microseconds
  digitalWrite(trigPin, LOW);        // Set the trigPin low
  
  duration = pulseIn(echoPin, HIGH); // Read the echoPin, returns the sound wave travel time in microseconds
  distance = duration * 0.034 / 2;   // Calculate the distance in cm
  
  if (distance <= MAX_DIS)           // If distance is less than or equal to MAX_DIS
  {
    return false;                    // Obstacle detected
  }
  else
  {
    return true;                     // No obstacle detected
  }
}