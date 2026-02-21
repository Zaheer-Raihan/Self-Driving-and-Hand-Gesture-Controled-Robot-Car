//visit robotrybd.com for RoboBox and more learning kit
#include <Servo.h>
#include <NewPing.h>

#define SERVO_PIN 8
#define ULTRASONIC_SENSOR_TRIG 12
#define ULTRASONIC_SENSOR_ECHO 13
#define MAX_REGULAR_MOTOR_SPEED 100
#define MAX_MOTOR_ADJUST_SPEED 200
#define DISTANCE_TO_CHECK 30

int speed = 200;

//Right motor
int enableRightMotor=11;
int rightMotorPin1=9;
int rightMotorPin2=10;

//Left motor
int enableLeftMotor=3;
int leftMotorPin1=5;
int leftMotorPin2=6;

NewPing mySensor(ULTRASONIC_SENSOR_TRIG, ULTRASONIC_SENSOR_ECHO, 400);
Servo myServo;
void setup()
{
  // put your setup code here, to run once:
  pinMode(enableRightMotor,OUTPUT);
  pinMode(rightMotorPin1,OUTPUT);
  pinMode(rightMotorPin2,OUTPUT);
  
  pinMode(enableLeftMotor,OUTPUT);
  pinMode(leftMotorPin1,OUTPUT);
  pinMode(leftMotorPin2,OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90);
  rotateMotor(0,0);

  Serial.begin(9600);

}

void loop()
{

  if(Serial.available())
  {
    char val = Serial.read();

    if(val == 'f')
    {
      forward();
    }
    else if(val == 'b')
    {
      backward();
    }
    else if(val == 'l')
    {
      left();
    }
    else if(val == 'r')
    {
      right();
    }
    else if(val == 'j')
    {
      f_right();
    }
    else if(val == 'k')
    {
      b_right();
    }
    else if(val == 'm')
    {
      f_left();
    }
    else if(val == 'n')
    {
      b_left();
    }
    else if(val == 's')
    {
      stop();
    }
  }
  else{
    int distance = mySensor.ping_cm();

    //If distance is within 30 cm then adjust motor direction as below
    if (distance > 0 && distance < DISTANCE_TO_CHECK)
    {
      //Stop motors
      rotateMotor(0, 0);
      delay(500);  
        
      //Reverse motors
      rotateMotor(-MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED);        
      delay(200);
      
      //Stop motors
      rotateMotor(0, 0);
      delay(500);
      
      //Rotate servo to left    
      myServo.write(180);
      delay(500);

      //Read left side distance using ultrasonic sensor
      int distanceLeft = mySensor.ping_cm();    

      //Rotate servo to right
      myServo.write(0);    
      delay(500);    

      //Read right side distance using ultrasonic sensor   
      int distanceRight = mySensor.ping_cm();

      //Bring servo to center
      myServo.write(90); 
      delay(500);        
      
      if (distanceLeft == 0 )
      {
        rotateMotor(MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED);
        delay(200);
      }
      else if (distanceRight == 0 )
      {
        rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED);
        delay(200);
      }
      else if (distanceLeft >= distanceRight)
      {
        rotateMotor(MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED);
        delay(200);
      }
      else
      {
        rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED);
        delay(200);      
      }
      rotateMotor(0, 0);    
      delay(200);     
    }
    else
    {
      rotateMotor(MAX_REGULAR_MOTOR_SPEED, MAX_REGULAR_MOTOR_SPEED);
    }
  }

}


void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1,LOW);
    digitalWrite(rightMotorPin2,HIGH);    
  }
  else if (rightMotorSpeed >= 0)
  {
    digitalWrite(rightMotorPin1,HIGH);
    digitalWrite(rightMotorPin2,LOW);      
  }

  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1,LOW);
    digitalWrite(leftMotorPin2,HIGH);    
  }
  else if (leftMotorSpeed >= 0)
  {
    digitalWrite(leftMotorPin1,HIGH);
    digitalWrite(leftMotorPin2,LOW);      
  }

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));    
}


void stop() {
  analogWrite(enableLeftMotor, 0);
  analogWrite(enableRightMotor, 0);
}

void forward() {
  digitalWrite (leftMotorPin1, HIGH);  
  digitalWrite (leftMotorPin2, LOW);
  digitalWrite (rightMotorPin1, HIGH);
  digitalWrite (rightMotorPin2, LOW);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, speed);
}

void backward() {
  digitalWrite (leftMotorPin1, LOW);  
  digitalWrite (leftMotorPin2, HIGH);
  digitalWrite (rightMotorPin1, LOW);
  digitalWrite (rightMotorPin2, HIGH);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, speed);
}

void left() {
  digitalWrite (leftMotorPin1, LOW);  
  digitalWrite (leftMotorPin2, HIGH);
  digitalWrite (rightMotorPin1, HIGH);
  digitalWrite (rightMotorPin2, LOW);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, speed);
}

void right() {
  digitalWrite (leftMotorPin1, HIGH);  
  digitalWrite (leftMotorPin2, LOW);
  digitalWrite (rightMotorPin1, LOW);
  digitalWrite (rightMotorPin2, HIGH);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, speed);
}

void f_left() {
  digitalWrite (leftMotorPin1, HIGH);  
  digitalWrite (leftMotorPin2, LOW);
  digitalWrite (rightMotorPin1, HIGH);
  digitalWrite (rightMotorPin2, LOW);

  analogWrite(enableLeftMotor, 0);
  analogWrite(enableRightMotor, speed);
}

void f_right() {
  digitalWrite (leftMotorPin1, HIGH);  
  digitalWrite (leftMotorPin2, LOW);
  digitalWrite (rightMotorPin1, HIGH);
  digitalWrite (rightMotorPin2, LOW);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, 0);
}

void b_left() {
  digitalWrite (leftMotorPin1, LOW);
  digitalWrite (leftMotorPin2, HIGH);
  digitalWrite (rightMotorPin1, LOW);
  digitalWrite (rightMotorPin2, HIGH);

  analogWrite(enableLeftMotor, 0);
  analogWrite(enableRightMotor, speed);
}

void b_right() {
  digitalWrite (leftMotorPin1, LOW);
  digitalWrite (leftMotorPin2, HIGH);
  digitalWrite (rightMotorPin1, LOW);
  digitalWrite (rightMotorPin2, HIGH);

  analogWrite(enableLeftMotor, speed);
  analogWrite(enableRightMotor, 0);
}







