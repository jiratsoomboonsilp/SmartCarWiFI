#include <Thotsakan.h>
void setup() {
  Serial.begin(115200);
 motor(1,-100);
 motor(2,100);
  delay(2500);
}
void loop()  {

  if((analogRead(0)>100)&&(analogRead(1)>100)) {
motor(1,-100);
motor(2,100);
  }
  if(analogRead(0)<100) {
motor(1,100);
motor(2,-100);
delay(50);
motor(1,-100);
motor(2,-100);
delay(400);
  }
  if(analogRead(1)<100) {
motor(1,100);
motor(2,-100);
delay(50);
motor(1,100);
motor(2,100);
delay(400);
  }
  if(analogRead(2)>300) {
motor(1,100);
motor(2,100);
delay(70);

  }
  

if(analogRead(6)>300) {
motor(1,-100);
motor(2,-100);
delay(700);

  }
{  if((analogRead(4)>300)&&(analogRead(5)>300)) {
motor(1,-100);
motor(2,100);
delay(1);
  }
 else if(analogRead(4)>300) {
motor(1,100);
motor(2,100);
delay(70);

  }
 else if(analogRead(5)>300) {
motor(1,-100);
motor(2,-100);
delay(70);

  }}
}
