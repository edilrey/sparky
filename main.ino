#include <AFMotor.h>
#include <Servo.h>
 
//initial motors pin
AF_DCMotor motor1(1); 
AF_DCMotor motor2(2); 
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);
Servo myServo;
 
char command; 
 
void setup() 
{       
  Serial.begin(9600);  //Set the baud rate to your Bluetooth module.
  myServo.attach(10);
  myServo.write(20);

}
 
void loop(){
  if(Serial.available() > 0){ 
    command = Serial.read(); 
    Stop(); //initialize with motors stoped
    //Change pin mode only if new command is different from previous.   
    //Serial.println(command);
    switch(command){
     case 'F':
        forward();
        break;
      case 'B':
        back();
        break;
      case 'L':
        left();
        break;
      case 'R':
        right();
        break;
      case 'G':
        forward_Left();
        break;
      case 'I':
        forward_Right();
        break;
      case 'H':
        back_Left();
        break;
      case 'J':
        back_Right();
        break;
      case 'S':
        Stop();
        break;
      case '0'...'9':
        setServoAngle(map(command - '0', 0, 9, 10, 100));
        break;
      case 'q':
        setServoAngle(100); // Max angle for speed 100
        break;
      case 'D':
        stopAll();
        break;
  }
  }
}
 
void forward()
{
  motor1.setSpeed(255);
  motor1.run(FORWARD);
  motor2.setSpeed(255);
  motor2.run(FORWARD);
  motor3.setSpeed(255);
  motor3.run(FORWARD);
  motor4.setSpeed(255);
  motor4.run(FORWARD);

}
 
void back()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(BACKWARD); //rotate the motor anti-clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(BACKWARD); //rotate the motor anti-clockwise
  motor3.setSpeed(255); //Define maximum velocity
  motor3.run(BACKWARD); //rotate the motor anti-clockwise
  motor4.setSpeed(255); //Define maximum velocity
  motor4.run(BACKWARD); //rotate the motor anti-clockwise
}
 
void left()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(FORWARD); //rotate the motor anti-clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(BACKWARD); //rotate the motor anti-clockwise
  motor3.setSpeed(255); //Define maximum velocity
  motor3.run(BACKWARD);  //rotate the motor clockwise
  motor4.setSpeed(255); //Define maximum velocity
  motor4.run(FORWARD);  //rotate the motor clockwise
}
 
void right()
{

  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(BACKWARD); //rotate the motor clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(FORWARD); //rotate the motor clockwise
  motor3.setSpeed(255); //Define maximum velocity
  motor3.run(FORWARD); //rotate the motor anti-clockwise
  motor4.setSpeed(255); //Define maximum velocity
  motor4.run(BACKWARD); //rotate the motor anti-clockwise
} 


void forward_Right() {
  motor2.setSpeed(255);  //Define maximum velocity
  motor2.run(FORWARD);  //rotate the motor anti-clockwise
  motor3.setSpeed(255);  //Define maximum velocity
  motor3.run(FORWARD);  //rotate the motor anti-clockwise
  motor4.setSpeed(255);  //Define maximum velocity
  motor4.run(FORWARD);   //rotate the motor clockwise
  motor1.setSpeed(255); 
  motor1.run(BACKWARD);
  
}

void forward_Left() {
  motor3.setSpeed(255);  //Define maximum velocity
  motor3.run(FORWARD);  //rotate the motor anti-clockwise
  motor1.setSpeed(255);  //Define maximum velocity
  motor1.run(FORWARD);   //rotate the motor clockwise
  motor4.setSpeed(255);  //Define maximum velocity
  motor4.run(FORWARD);   //rotate the motor clockwise
  motor2.setSpeed(255); 
  motor2.run(BACKWARD);
}

void back_Left() {
  motor2.setSpeed(225);  //Define maximum velocity
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor3.setSpeed(225);  //Define maximum velocity
  motor3.run(BACKWARD);  //rotate the motor anti-clockwise
  motor1.setSpeed(225);  //Define maximum velocity
  motor1.run(BACKWARD);   //rotate the motor clockwise
  motor4.setSpeed(255); 
  motor4.run(FORWARD);
}

void back_Right() {
  motor2.setSpeed(225);  //Define maximum velocity
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor1.setSpeed(255);  //Define maximum velocity
  motor1.run(BACKWARD);   //rotate the motor clockwise
  motor4.setSpeed(255);  //Define maximum velocity
  motor4.run(BACKWARD);   //rotate the motor clockwise
  motor3.setSpeed(255); 
  motor3.run(FORWARD);
}

 
void Stop()
{
  motor1.setSpeed(0); //Define minimum velocity
  motor1.run(RELEASE); //stop the motor when release the button
  motor2.setSpeed(0); //Define minimum velocity
  motor2.run(RELEASE); //rotate the motor clockwise
  motor3.setSpeed(0); //Define minimum velocity
  motor3.run(RELEASE); //stop the motor when release the button
  motor4.setSpeed(0); //Define minimum velocity
  motor4.run(RELEASE); //stop the motor when release the button
} 

int speedToAngle(int speed) {
  // Calculate servo angle based on the speed command
  return constrain(speed * 10 + 10, 10, 100); // Ensure the angle is between 10 and 100
}

void setServoAngle(int angle) {
  myServo.write(angle);
}

void stopAll() {
  Stop();
  myServo.write(20); // Set servo back to a neutral position
}