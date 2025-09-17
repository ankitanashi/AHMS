/* trigpin D3 OF NODE MCU
echopin D4 OF NODE MCU
vcc to vcc of NODEMCU
gnd to gnd of NODEMCU

display sda to d1 of NODEMCU
scl to d2 of NODEMCU
vcc to vcc of nodemcu
gnd to gnd of nodemcu
*/
// includes the LiquidCrystal Library
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
// Maximum distance we want to ping for (in centimeters).
#define max_distance 200

const int trigPin = D3;
const int echoPin = D4;           
long duration;
int distance;
int distance1;
void setup() 
{
  Wire.begin(D1, D2);
  lcd.backlight();
  lcd.begin(16,2); // Initializes the interface to the LCD screen
  lcd.setCursor(0, 0);
  lcd.print("Automatic Height");
  lcd.setCursor(1, 0);
  lcd.print("Measuring Device");
  delay(2000);
  Serial.begin(9600); 
  Serial.println();
  Serial.println("Starting...");
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  lcd.clear();
}

void loop() 
{
  lcd.backlight();
  // Write a pulse to the HC-SR04 Trigger Pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the response from the HC-SR04 Echo Pin
  duration = pulseIn(echoPin, HIGH);
  
  // Determine distance from duration
  // Use 343 metres per second as speed of sound
  distance= duration*0.0343/2;
  distance1= 180 - distance ;
  // Prints "Distance: <value>" on the first line of the LCD
  Serial.println(distance1);
  lcd.setCursor(0,0);
  lcd.print("HEIGHT: ");
  lcd.print(distance1);
  lcd.print("  cm  ");
  delay(500);
}
