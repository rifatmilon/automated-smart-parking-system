#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27,16,2);
Servo parkingGate;

int count = 5;
int in = 0;
int out = 0;
const int inGate= 12;
const int outGate= 11;
const int redLight= 9;
const int greenLight= 8;
const int orangeLight = 10;
const int gate= 7;


void setup() {
  pinMode(inGate,INPUT);
  pinMode(outGate,INPUT);
  pinMode(redLight,OUTPUT);
  pinMode(greenLight,OUTPUT);
  pinMode(orangeLight,OUTPUT);
  Serial.begin(9600);
  lcd.begin(16,2);
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Smart Parking");
  lcd.setCursor(0,1);
  lcd.print("Space left: ");
  lcd.print(count);
  parkingGate.attach(gate);
  parkingGate.write(-100);
}
void loop() {
  if((digitalRead(inGate)==LOW) && in==0){
    
    if(count>0){
    /*for(i=0;i<3;i++){
      digitalWrite(greenLight,HIGH);
      delay(100);
      digitalWrite(greenLight,LOW);
      delay(100);
      }*/
      in = 1;
      if(out==0){
        digitalWrite(greenLight,HIGH);
    Serial.print("Car In.");
    Serial.println();
    parkingGate.write(100);
    lcd.begin(16,2);
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Welcome");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    count=count-1;
    lcd.print(count);
    delay(2000);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Smart Parking");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    lcd.print(count);
    //Serial.print("hi");
    digitalWrite(orangeLight,HIGH);
    digitalWrite(greenLight,LOW);
    }
    }
    else{
    digitalWrite(redLight,HIGH);
    lcd.begin(16,2);
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Parking is full.");
    lcd.print("Space left: ");
    lcd.print(count);
    digitalWrite(redLight,LOW);
    delay(2000);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Smart Parking");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    lcd.print(count);
    }
  
  }
     
  if (digitalRead(outGate)==LOW && out==0){
      if(count<5){
        out = 1;
        if(in==0){
          digitalWrite(greenLight,HIGH);
          
    Serial.print("Car Out.");
    Serial.println();
    parkingGate.write(100);
    lcd.begin(16,2);
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Bye Bye");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    count=count+1;
    lcd.print(count);
    delay(2000);    
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Smart Parking");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    lcd.print(count);
    digitalWrite(orangeLight,HIGH);
    digitalWrite(greenLight,LOW);
  }
      }
   else{
    digitalWrite(redLight,HIGH);
    lcd.begin(16,2);
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Where are you");
    lcd.setCursor(0,1);
    lcd.print("come from?");
    digitalWrite(redLight,LOW);
    delay(2000);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Smart Parking");
    lcd.setCursor(0,1);
    lcd.print("Space left: ");
    lcd.print(count);
  }
}
if((in==1) && (out==1)){
  digitalWrite(orangeLight,LOW);
  delay(2000);
  parkingGate.write(-100);
  in=0;
  out=0;
}
}
