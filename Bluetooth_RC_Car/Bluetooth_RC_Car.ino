/*
  UtGo Tech

  Arduino Bluetooth Controlled Car
  Install Adafruit Motor Shield Library V1 before uploading this code.
  

  -> If you need helping guide on how to install library for the motor shield or how to use motor shield then
     watch this: https://youtu.be/vooJEyco1J4

     Caution: Remove the jumper or switch off the battery switch before connecting the Arduino board to computer.

     For more support contact me on Instagram: https://www.instagram.com/utgo_tech/


*/


#include <AFMotor.h>
#include <SoftwareSerial.h>

SoftwareSerial bluetoothSerial(9, 10);  // RX, TX

//initial motors pin
AF_DCMotor motor1(1, MOTOR12_1KHZ);
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);

char command;
int speed = 180;
int speed_reducing_factor = 3;

void setup() {
  bluetoothSerial.begin(9600);  //Set the baud rate for the Bluetooth module.
}

void loop() {
  if (bluetoothSerial.available() > 0) {
    command = bluetoothSerial.read(); 
    //Stop();  //initialize with motors stopped

    if (command == 'F') Forward();  // check string then call a function or set a value
    else if (command == 'B') Backward();
    else if (command == 'R') TurnRight();
    else if (command == 'L') TurnLeft();
    else if (command == 'G') ForwardLeft();
    else if (command == 'H') BackwardLeft();
    else if (command == 'I') ForwardRight();
    else if (command == 'J') BackwardRight();
    else if (command == 'S') Stop();
    else if (command == '0') speed = 120;
    else if (command == '1') speed = 150;
    else if (command == '2') speed = 150;
    else if (command == '3') speed = 175;
    else if (command == '4') speed = 175;
    else if (command == '5') speed = 200;
    else if (command == '6') speed = 200;
    else if (command == '7') speed = 220;
    else if (command == '8') speed = 220;
    else if (command == '9') speed = 255;
    else if (command == 'q') speed = 255;
  }
}

void Forward() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(FORWARD);  //rotate the motor clockwise
  motor2.run(FORWARD);  //rotate the motor clockwise
  motor3.run(FORWARD);  //rotate the motor clockwise
  motor4.run(FORWARD);  //rotate the motor clockwise
}

void Backward() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(BACKWARD);  //rotate the motor anti-clockwise
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor3.run(BACKWARD);  //rotate the motor anti-clockwise
  motor4.run(BACKWARD);  //rotate the motor anti-clockwise
}

void TurnLeft() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(BACKWARD);  //rotate the motor anti-clockwise
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor3.run(FORWARD);   //rotate the motor clockwise
  motor4.run(FORWARD);   //rotate the motor clockwise
}

void TurnRight() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(FORWARD);   //rotate the motor clockwise
  motor2.run(FORWARD);   //rotate the motor clockwise
  motor3.run(BACKWARD);  //rotate the motor anti-clockwise
  motor4.run(BACKWARD);  //rotate the motor anti-clockwise
}

void ForwardLeft() {
  motor1.setSpeed(speed / speed_reducing_factor);
  motor2.setSpeed(speed / speed_reducing_factor);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(FORWARD);  //rotate the motor clockwise
  motor2.run(FORWARD);  //rotate the motor clockwise
  motor3.run(FORWARD);  //rotate the motor clockwise
  motor4.run(FORWARD);  //rotate the motor clockwise
}

void BackwardLeft() {
  motor1.setSpeed(speed / speed_reducing_factor);
  motor2.setSpeed(speed / speed_reducing_factor);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
  motor1.run(BACKWARD);  //rotate the motor anti-clockwise
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor3.run(BACKWARD);  //rotate the motor anti-clockwise
  motor4.run(BACKWARD);  //rotate the motor anti-clockwise
}

void ForwardRight() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed / speed_reducing_factor);
  motor4.setSpeed(speed / speed_reducing_factor);
  motor1.run(FORWARD);  //rotate the motor clockwise
  motor2.run(FORWARD);  //rotate the motor clockwise
  motor3.run(FORWARD);  //rotate the motor clockwise
  motor4.run(FORWARD);  //rotate the motor clockwise
}

void BackwardRight() {
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed / speed_reducing_factor);
  motor4.setSpeed(speed / speed_reducing_factor);
  motor1.run(BACKWARD);  //rotate the motor anti-clockwise
  motor2.run(BACKWARD);  //rotate the motor anti-clockwise
  motor3.run(BACKWARD);  //rotate the motor anti-clockwise
  motor4.run(BACKWARD);  //rotate the motor anti-clockwise
}

void Stop() {
  motor1.setSpeed(0);
  motor2.setSpeed(0);
  motor3.setSpeed(0);
  motor4.setSpeed(0);
  motor1.run(RELEASE);  //stop the motor when release the button
  motor2.run(RELEASE);  //stop the motor when release the button
  motor3.run(RELEASE);  //stop the motor when release the button
  motor4.run(RELEASE);  //stop the motor when release the button
}
