#include <Servo.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27,16,2);
unsigned long lastMillis = 0;

Servo myservo;
Servo myservo1;

//LDR sensor declaring
int sensorPin = A0; 
int sensorPin1 = A1; 
int sensorPin2 = A2; 
int sensorPin3 = A3;
// declaring solar panel
int curfisrt = A7; 
int cur = A8;

//sensor value declaring
int sensorValue = 0;
int sensorValue1 = 0;
int sensorValue2 = 0;
int sensorValue3 = 0;

//button declaring
int autoB = 4;        //auto button
int secondSV = 2;     //second button for second motor switching 
int disable = 12;     //disable button

int state = 0;        // state value for button value keeping
int secondMot = 0;    // this value is for second motor button value keeping

void setup() {
 
  lcd.init();
  lcd.backlight();
 

Serial.begin(9600);
 myservo.attach(8);
 myservo1.attach(7);
pinMode(autoB, INPUT);
pinMode(secondSV , INPUT);
 myservo.write(0);
 myservo1.write(0);
 Serial.begin(9600); 
}

void loop() {

   autoB = digitalRead(4);
  secondSV  = digitalRead(2);
  disable = digitalRead(12);
 //Serial.println("state value");
 //Serial.println(state);
  display();
 //Serial.println("state 2 value");
 //Serial.println(secondMot);
  if (state!=HIGH){
    manual();
    
  }
  else 
  { 
    
  automatictracking();
  }

}

//manual method for manual changes
void manual(){

Serial.println("Manual Mode running: ");
  
  if(secondMot == HIGH)
  {
 manual2();
  }
  else if (secondMot == LOW){
    Serial.println("Manual for First motor is running: ");
  myservo.write(map(analogRead(A6), 0, 1023, 0, 180));
  }
  
  if( autoB == HIGH){
  state = HIGH;
  }
  if (secondSV  == HIGH){
  secondMot = HIGH;
  }

}

//manual2 method for second motor changes  
void manual2(){
 Serial.println("Manual for Second motor is running: ");
 myservo1.write(map(analogRead(A6), 0, 1023, 0, 180));
   
   display();
 Serial.println(secondMot);
 if (disable == HIGH){
  state=LOW;
  secondMot = LOW;
}
  
}

//automatic tracking method for auto tracking
void automatictracking(){
 sensorValue = analogRead(sensorPin); 
 sensorValue1 = analogRead(sensorPin1); 
 sensorValue2 = analogRead(sensorPin2); 
 sensorValue3 = analogRead(sensorPin3); 

Serial.print("  Automatation running : ");
Serial.print("  Sensor 1 value : ");
Serial.println(sensorValue);
Serial.print("  Sensor 2 value : ");
Serial.println(sensorValue1);
Serial.print("  Sensor 3 value : ");
Serial.println(sensorValue2);
Serial.print("  Sensor 4 value : ");
Serial.println(sensorValue3);
display();
  
int average_top = (sensorValue + sensorValue1)/2;
 //Serial.print(" average top value : ");
// Serial.println(average_top);
  
int average_bottom = (sensorValue2 + sensorValue3)/2;
// Serial.print(" average btm value : ");
// Serial.println(average_bottom);

int average_left = (sensorValue + sensorValue2)/2;
// Serial.print(" average left value : ");
// Serial.println(average_left);

int average_right = (sensorValue1 + sensorValue3)/2;
// Serial.print(" average right value : ");
// Serial.println(average_right);
  
 int differ2s = average_top-average_bottom;
 int differ1s = average_right-average_left;
  
   //differ 2 is for up and down movements 
  if(differ2s >= 3 ){
    if(differ2s>0){
    if (myservo.read() < 180) {
          myservo.write(myservo.read()+10);
        }
    }
  }
  if (differ2s <= -3){
    if (differ2s <0){
      if ( myservo.read() > 0){
        myservo.write(myservo.read()-10);
      }
    }
  }
  
  //left and right 
  if(differ1s >= 3 ){
    if(differ1s>0){
    if (myservo1.read() < 180) {
      Serial.println("here");
      Serial.println(myservo.read());
          myservo1.write(myservo1.read()+10);
        }
    }
  }
  if (differ1s <= -3){
    if (differ1s <0){
      if ( myservo1.read() > 0){
        myservo1.write(myservo1.read()-10);
      }
    }
  }
  if (disable == HIGH){
  state = LOW;
  }
  
}

void display(){
    float volt = analogRead(A7)*5.0/1023;               
    float current = analogRead(A8)*5.0/1023;     
    Serial.print("cur:"); 
   
    Serial.println(current); 
    
 // lcd.clear();
 if (millis() - lastMillis > 100) {
      

     lcd.setCursor(0,0);
     lcd.print("Current Value :");
     lcd.setCursor(0,1);
    lcd.print(current);
     delay(500);
  }
}
