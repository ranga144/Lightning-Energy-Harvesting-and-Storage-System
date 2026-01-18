#include<Wire.h>
#include<LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

// Pin definitions
const int voltagePin = PA1;  // Pin for voltage measurement
const int currentPin = PA0;  // Pin for ACS712 current sensor

// Calibration constants for series battery connection
const float voltageDividerRatio = 4.6; // Adjust based on your new resistor values (e.g., R1 = 10kΩ, R2 = 2kΩ)
const float referenceVoltage = 3.3;    // ESP32 reference voltage (3.3V)
const int adcResolution = 4095;        // 12-bit ADC resolution for ESP32

// ACS712 constants (for current sensor)
const float sensitivity = 0.185;       // ACS712 5A version sensitivity in V/A

float voltage,current,val;

int ldr=PB10;

void setup() 
{
  // put your setup code here, to run once:
   Serial.begin(9600);
   lcd.init();
   lcd.backlight();
   lcd.clear();
   lcd.setCursor(0,0);
   lcd.print("Voltage and");
   lcd.setCursor(0,1);
   lcd.print("Current");
   Serial.println("Voltage and current Sensor");
   delay(1000);
  pinMode(voltagePin, INPUT);
  pinMode(currentPin, INPUT);
  pinMode(ldr,INPUT);
 

}

void loop()
{
  // put your main code here, to run repeatedly:
 
  VOLTAGE_CURRENT();
  LDR_CHECK();

}

void LDR_CHECK()
{
  int ldrval=digitalRead(ldr);
  Serial.println("LDR:"+String(ldrval));
  lcd.clear();
  lcd.print("LDR:"+String(ldrval));
  delay(1000);
}



void VOLTAGE_CURRENT()
{
    int voltageReading = analogRead(voltagePin);
    
  voltage = (voltageReading * referenceVoltage / adcResolution) * voltageDividerRatio;
  
  // Current reading from ACS712
  int currentReading = analogRead(currentPin);
  float currentVoltage = (currentReading * referenceVoltage / adcResolution);
  current = (currentVoltage - referenceVoltage / 2) / sensitivity; // Calculate current in Amps

  // Display voltage and current values
  Serial.println("Voltage_S:"+String(voltageReading));
  Serial.println("Current_S:"+String(currentReading));
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");
  
  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" A");

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Voltage:");
  lcd.setCursor(9,0);
  lcd.print(voltage);
  lcd.setCursor(14,0);
  lcd.print("V");
  lcd.setCursor(0,1);
  lcd.print("Current:");
  lcd.setCursor(8,1);
  lcd.print(current);
  lcd.setCursor(12,1);
  lcd.print("A");
  
  
  // Delay before next reading
  delay(1500);
}