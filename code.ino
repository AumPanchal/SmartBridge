#include <Servo.h>

#define BUZZER 3
const int sensor=A1;
float sm;

Servo myservo1;
Servo myservo2;

void setup()
{
pinMode(sensor,INPUT); // Configuring pin A1 as input
pinMode(BUZZER, OUTPUT);
Serial.begin(9600);
myservo1.attach(6);
myservo2.attach(7);

myservo1.write(0);
myservo2.write(90);


}
void loop()
{

sm=analogRead(sensor);
sm=(sm*100)/1023; // Scale the reading to a 0-100 range

if(sm>50)
 {

  digitalWrite(BUZZER, HIGH);
  myservo1.write(90);
  myservo2.write(0);
  delay(500);
 }

 else
  {

  digitalWrite(BUZZER, LOW);
  myservo1.write(0);
  myservo2.write(90);
  delay(500);
  }

delay(10);
}
