// Motor control pins for motor 1 (left motor)
const int enA = 10;
const int in1 = 8;
const int in2 = 7;

// Motor control pins for motor 2 (right motor)
const int enB = 9;
const int in3 = 6;
const int in4 = 5;

int sensorsValue[5];  // Sensor values
int motorSpeed;
int baseSpeed = 61;
int rightSpeed, leftSpeed;
int maxSpeed = 200;
int sum_error = 0;

// PID variables
int error = 0;
int pre_error = 0;
int Kp = 3;
int Kd = 0;
int Ki = 0;

const int photoresistorPin = A5;  // Photoresistor connected to analog pin A5
int lightThreshold = 600;         // Threshold for detecting light flash
int count = 0;
int lastLDRState = 0;

const int triggerPin = 4;
const int echoPin = 3;

// Motor control function using L298N
void motor(int motorID, int speed) {
  if (motorID == 1) {
    if (speed > 0) {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
    } else if (speed < 0) {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      speed = -speed;
    } else {
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
    }
    analogWrite(enA, speed);  // Set motor speed (0 to 255)
  } else if (motorID == 2) {
    if (speed > 0) {
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
    } else if (speed < 0) {
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      speed = -speed;
    } else {
      digitalWrite(in3, LOW);
      digitalWrite(in4, LOW);
    }
    analogWrite(enB, speed);  // Set motor speed (0 to 255)
  }
}

void waitForFlashes(int pin) {
  for (int i = 0; i < 100; i++) {
    int LDR = analogRead(pin);
    Serial.println(LDR);
    int reading = 0;
    if (LDR < 500) {
      reading = 1;
    } else {
      reading = 0;
    }
    if (reading != lastLDRState) {
      if (lastLDRState == 0) {
        if (count != 2) {
          count++;
          Serial.println(count);
        }
      }
      lastLDRState = reading;
    }
    if (count == 0) {
      i = 0;
    }
    delay(50);
  }
}

void checkLDR(int num) {
  if (num == 1) {
    count = 0;
    motor(1, baseSpeed+5);
    motor(2, -baseSpeed);
    delay(1500);
    Serial.println("Turn left");
  } else if (num == 2) {
    count = 0;
    motor(1, -baseSpeed);
    motor(2, baseSpeed+5);
    delay(1500);
    Serial.println("Turn right");
  }
}

// Function to check for light flashing
// bool isFlashing() {
//   int lightValue = analogRead(photoResistorPin);
//   return lightValue < lightThreshold;  // True if light detected (i.e., flash)
// }

// // Function to wait for flashes and decide direction
// void waitForFlashes() {
//   flashCount = 0;
//   while (!isFlashing())
//     ;  // Wait for the first flash
//   flashCount = 1;
//   Serial.print("Flashing 1");

//   unsigned long startTime = millis();    // บันทึกเวลาเริ่มต้น
//   while (millis() - startTime < 2000) {  // รอเป็นเวลา 2 วินาที
//     if (isFlashing()) {
//       flashCount = 2;  // ถ้ามีการกระพริบในช่วงนี้ ให้ตั้งค่า flashCount เป็น 2
//       printf("Flashing 2");
//       delay(1000);
//       break;           // ออกจากลูปถ้ามีการกระพริบ
//     }
//   }

//   // Execute based on flash count
//   if (flashCount == 1) {
//     // Turn left
//     motor(1, -baseSpeed);
//     motor(2, baseSpeed);
//     delay(1500);
//   } else if (flashCount == 2) {
//     // Turn right
//     motor(1, baseSpeed);
//     motor(2, -baseSpeed);
//     delay(1500);
//   }

//   motor(1, 0);
//   motor(2, 0);  // Stop motors after turning
// }

// Main control logic with sensor reading and PID control
long readUltrasonic() {
  digitalWrite(triggerPin, 0);
  delayMicroseconds(2);
  digitalWrite(triggerPin, 1);
  delayMicroseconds(10);
  digitalWrite(triggerPin, 0);
  return pulseIn(echoPin, 1);
}
int usecToCm(long microseconds) {
  return (int)microseconds / 29.4 / 2;
}
void Tl() {
  for (int i = 0; i < 5; i++) {
    sensorsValue[i] = analogRead(i);  // Read sensor values
  }
  int cm = usecToCm(readUltrasonic());
  Serial.println(cm);
  if (cm > 0 && cm < 20) {
    digitalWrite(enA, 0);
    digitalWrite(enB, 0);
    Serial.println("stop");
  } else {
    digitalWrite(enA, 1);
    digitalWrite(enB, 1);
  }
  // Stop if all sensors detect black
  if (sensorsValue[0] <= 975 && sensorsValue[2] <= 200 && sensorsValue[4] <= 650) {
    motor(1, 0);
    motor(2, 0);
    waitForFlashes(photoresistorPin);
    checkLDR(count);
    // return;
  }
  // Error calculation based on sensor values
  else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] >= 250 && sensorsValue[3] >= 700 && sensorsValue[4] <= 650) {
    error = 4;  //sensor 4 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] >= 250 && sensorsValue[3] <= 600 && sensorsValue[4] <= 650) {
    error = 3;  //sensor 3 4 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[2] <= 200 && sensorsValue[3] <= 600 && sensorsValue[4] <= 650) {
    error = 3;  //sensor 2 3 4 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] <= 200 && sensorsValue[3] >= 700 && sensorsValue[4] <= 650) {
    motor(1, -baseSpeed);
    motor(2, baseSpeed+5);
    delay(2500);
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] >= 250 && sensorsValue[3] <= 600 && sensorsValue[4] >= 800) {
    error = 2;  //sensor 3 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] <= 200 && sensorsValue[3] <= 600 && sensorsValue[4] >= 800) {
    error = 1;  //sensor 2 3 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] >= 300 && sensorsValue[2] <= 200 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    error = 0;  //sensor 2 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] <= 200 && sensorsValue[2] <= 200 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    error = -1;  //sensor 1 2 B
  } else if (sensorsValue[0] >= 980 && sensorsValue[1] <= 200 && sensorsValue[2] >= 250 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    error = -2;  //sensor 1 B
  } else if (sensorsValue[0] <= 975 && sensorsValue[1] <= 200 && sensorsValue[2] <= 200 && sensorsValue[4] >= 800) {
    error = -3;  //sensor 0 1 2 B
  } else if (sensorsValue[0] <= 975 && sensorsValue[1] <= 200 && sensorsValue[2] >= 250 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    error = -3;  //sensor 0 1 B
  } else if (sensorsValue[0] <= 975 && sensorsValue[1] >= 300 && sensorsValue[2] <= 200 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    motor(1, baseSpeed+5);
    motor(2, -baseSpeed);
    delay(2500);
  } else if (sensorsValue[0] <= 975 && sensorsValue[1] >= 300 && sensorsValue[2] >= 250 && sensorsValue[3] >= 700 && sensorsValue[4] >= 800) {
    error = -4;  //sensor 0 B
  }

  motorSpeed = Kp * error + Kd * (error - pre_error) + Ki * sum_error;
  leftSpeed = baseSpeed - motorSpeed;
  rightSpeed = baseSpeed + motorSpeed;

  if (leftSpeed > maxSpeed) leftSpeed = maxSpeed;
  if (rightSpeed > maxSpeed) rightSpeed = maxSpeed;

  if (leftSpeed < -maxSpeed) leftSpeed = -maxSpeed;
  if (rightSpeed < -maxSpeed) rightSpeed = -maxSpeed;

  motor(1, leftSpeed);
  motor(2, rightSpeed);
  delay(33);

  pre_error = error;
  sum_error += error;

  // Serial output for debugging
  Serial.print("Error: ");
  Serial.print(error);
  Serial.print(" | Previous Error: ");
  Serial.print(pre_error);
  Serial.print(" | Left Speed: ");
  Serial.print(leftSpeed);
  Serial.print(" | Right Speed: ");
  Serial.print(rightSpeed);
  Serial.print(" | Kp*Error: ");
  Serial.print(Kp * error);
  Serial.print(" | Kd*(Error - Previous Error): ");
  Serial.println(Kd * (error - pre_error));

  Serial.print(sensorsValue[0]);
  Serial.print("\t");
  Serial.print(sensorsValue[1]);
  Serial.print("\t");
  Serial.print(sensorsValue[2]);
  Serial.print("\t");
  Serial.print(sensorsValue[3]);
  Serial.print("\t");
  Serial.print(sensorsValue[4]);
  Serial.println("\t");
}

void setup() {
  Serial.begin(9600);                // Initialize Serial communication
  pinMode(photoresistorPin, INPUT);  // Setup photoresistor pin

  // Motor pins
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(triggerPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  Tl();
}
