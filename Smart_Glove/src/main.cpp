#include "main.h" // Include the corresponding header file

// Reset pin, MFIO pin definitions
int resPin = 4;  // Reset pin assignment to pin 4
int mfioPin = 5; // MFIO pin assignment to pin 5

SparkFun_Bio_Sensor_Hub bioHub(resPin, mfioPin); // Takes address, reset pin, and MFIO pin.
bioData body;                                    // Object to hold the sensor data
SoftwareSerial RF(3, 2);                         // RX, TX pins for SoftwareSerial
LiquidCrystal_I2C lcd(0x27, 16, 2);              // Set the LCD I2C address to 0x27 for a 16 chars and 2 line display

int pb = 98;  // Previous pulse/heart rate value
int ox = 95;  // Previous oxygen value

void setup() 
{ 
  Serial.begin(9600);          // Start the Serial communication to send messages to the computer
  RF.begin(9600);              // Initialize RF communication at 9600 baud
  lcd.init();                  // Initialize the LCD display
  lcd.backlight();             // Turn on LCD backlight
  lcd.setCursor(0, 0);         // Set cursor to first row, first column
  lcd.print("Wireless Hand "); // Display title on first line
  lcd.setCursor(0, 1);         // Set cursor to second row, first column
  lcd.print("Control Robot");  // Display subtitle on second line

  Wire.begin();                // Initialize I2C communication
  int result = bioHub.begin(); // Initialize bio sensor hub
  if (result == 0)             // Zero errors!
    Serial.println("Sensor started!"); // Print success message
  else                         // If initialization failed
    Serial.println("Could not communicate with the sensor!!!"); // Print error message

  Serial.println("Configuring Sensor...."); // Print configuration status
  
  // Configuring just the BPM settings.
  int error = bioHub.configBpm(MODE_ONE); // Configure BPM sensor in mode one
  if (error == 0)                         // Zero errors!
  { 
    Serial.println("Sensor configured."); // Print success message
  } 
  else                                    // If configuration failed
  { 
    Serial.println("Error configuring sensor."); // Print error message
    Serial.print("Error: ");              // Print error label
    Serial.println(error);                // Print error code
  } 
  delay(2000);                            // Wait 2 seconds before continuing
} 

bool flagSMS = true;  // Flag for SMS functionality
void loop() // Main loop function runs continuously
{ 
  int x = analogRead(X); // Read X-axis analog value from accelerometer
  int y = analogRead(Y); // Read Y-axis analog value from accelerometer
  int z = analogRead(Z); // Read Z-axis analog value from accelerometer

  Serial.print("X -> ");   // Print X-axis label
  Serial.print(x);         // Print X-axis value
  Serial.print("\tY -> "); // Print tab and Y-axis label
  Serial.println(y);       // Print Y-axis value with newline

  directions(x, y);        // Call directions function with X and Y values

  if (z < 430 && flagSMS)  // If Z-axis is low and SMS flag is true
  { 
    RF.print("E");         // Send emergency signal via RF
    flagSMS = false;       // Reset SMS flag to prevent repeated signals
  } 
  else if (z > 500 && !flagSMS) // If Z-axis is high and SMS flag is false
  { 
    flagSMS = true;        // Reset SMS flag to allow new emergency signals
  } 

  body = bioHub.readBpm();         // Read BPM and oxygen data from bio sensor
  Serial.print("Heartrate: ");     // Print heart rate label
  Serial.println(body.heartRate);  // Print heart rate value
  Serial.print("Confidence: ");    // Print confidence label
  Serial.println(body.confidence); // Print confidence value
  Serial.print("Oxygen: ");        // Print oxygen label
  Serial.println(body.oxygen);     // Print oxygen value
  Serial.print("Status: ");        // Print status label
  Serial.println(body.status);     // Print status value

  if (body.status == 3) // If sensor status indicates valid reading
  {
    lcd.clear();                   // Clear LCD display
    lcd.setCursor(0, 0);           // Set cursor to first row, first column
    lcd.print("Pulse(bpm):");      // Display pulse label
    if (body.heartRate > 0)        // If heart rate reading is positive
    { 
      pb = body.heartRate;         // Store current heart rate as previous value
      lcd.print(body.heartRate);   // Display current heart rate on LCD
      
      if (body.heartRate > BPM_Alarm_Level) // If heart rate exceeds alarm threshold
      { 
        RF.print("H");             // Send high heart rate signal via RF
        Serial.println("Help! Heart Rate is High!!!"); // Print alarm message
        delay(5000);               // Wait 5 seconds
      } 
    } 
    else                           // If heart rate reading is invalid
      lcd.print(pb);               // Display previous heart rate value

    lcd.setCursor(0, 1);           // Set cursor to second row, first column
    lcd.print("Oxygen(%):");       // Display oxygen label
    
    if (body.oxygen > 0)           // If oxygen reading is positive
    {
      ox = body.oxygen;            // Store current oxygen level as previous value
      lcd.print(ox);               // Display current oxygen level on LCD
    }
    else
      lcd.print(ox);               // Display previous oxygen value

    // If O2 level is below the preset Level, tell the Car to send an SMS
    if (body.oxygen < Oxygen_Alarm_Level)
    {
      RF.print("K");                        // Send low oxygen signal via RF
      Serial.println("Help! O2 is LOW!!!"); // Print alarm message
      delay(5000);                          // Wait 5 seconds
    }
  }

  delay(250);                  // Wait for 250 milliseconds before next loop iteration
}


void directions(int x, int y) // Function to determine movement direction based on X and Y axis
{ 
  if (x > ANGLE_MAX)       // If X-axis value exceeds maximum threshold
  { 
    Serial.print("FD + "); // Print forward direction indicator
    RF.print("F");         // Send forward command via RF
  } 
  else if (x < ANGLE_MIN)  // If X-axis value is below minimum threshold
  { 
    Serial.print("BK + "); // Print backward direction indicator
    RF.print("B");         // Send backward command via RF
  } 
  else                     // If X-axis value is within normal range
  { 
    Serial.print("ST + "); // Print stop direction indicator
    RF.print("S");         // Send stop command via RF
  } 
  if (y > ANGLE_MAX)       // If Y-axis value exceeds maximum threshold
  { 
    Serial.print("LT + "); // Print left direction indicator
    RF.print("L");         // Send left command via RF
  } 
  else if (y < ANGLE_MIN)  // If Y-axis value is below minimum threshold
  { 
    Serial.print("RT + "); // Print right direction indicator
    RF.print("R");         // Send right command via RF
  } 
  else                     // If Y-axis value is within normal range
  { 
    Serial.print("TT + "); // Print straight direction indicator
    RF.print("T");         // Send straight command via RF
  } 
} 