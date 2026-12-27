// run with Arduino IDE
// before compailing install esp32 extension
// defining OUTPUT PINs
#define GPIO2  2  // PIN number: 24
#define GPIO4  4  // PIN number: 26
#define GPIO14 14 // PIN number: 12
#define GPIO15 15 // PIN number: 23
#define GPIO16 16 // PIN number: 27
#define GPIO23 23 // PIN number: 37
#define GPIO32 32 // PIN number:  7

//  defining INPUT PINs
#define GPIO1 1   // PIN number: 35
#define GPIO5 5   // PIN number: 29
#define GPIO3 3   // PIN number: 34
#define GPIO35 35 // PIN number:  6
#define GPIO34 34 // PIN number:  5
#define GPIO39 39 // PIN number:  4
#define GPIO17 17 // PIN number: 28
#define GPIO18 18 // PIN number: 30
#define GPIO19 19 // PIN number: 31
#define GPIO21 21 // PIN number: 33
#define GPIO22 22 // PIN number: 36

// defining TIMER value
unsigned long TIMER = 0;

// setup and config function
void setup() {
  // defining PINs Mode
  pinMode(GPIO4,  OUTPUT);  // Triac M2
  pinMode(GPIO15, OUTPUT);  // Relay Main
  pinMode(GPIO16, OUTPUT);  // Relay Luck
  pinMode(GPIO23, OUTPUT);  // Triac Flasher
  pinMode(GPIO14, OUTPUT);  // Relay Drict M1
  pinMode(GPIO2,  OUTPUT);  // Relay Direct M2
  pinMode(GPIO32,  OUTPUT); // Triac M1
  pinMode(GPIO1,   INPUT);  // SW - S2
  pinMode(GPIO5,   INPUT);  // SW - S1
  pinMode(GPIO3,   INPUT);  // Pot R18
  pinMode(GPIO35,  INPUT);  // Encoder M1.1
  pinMode(GPIO34,  INPUT);  // Encoder M1.2
  pinMode(GPIO39,  INPUT);  // Encoder M2.1
  pinMode(GPIO17,  INPUT);  // Encoder M2.2
  pinMode(GPIO18,  INPUT);  // Sensor
  pinMode(GPIO19,  INPUT);  // Manual - Close
  pinMode(GPIO21,  INPUT);  // Manual - Open
  pinMode(GPIO22,  INPUT);  // Zero - Cross
  digitalWrite(GPIO15, LOW);// Turn-off Motor at first
}

// main function
void loop() {
  digitalWrite(GPIO32, LOW);

  // LOW UP
  if (digitalRead(GPIO1) == LOW) {
    delay(200);
    if (digitalRead(GPIO1) == LOW) {
      if (digitalRead(GPIO15) == LOW) {
        digitalWrite(GPIO15, HIGH);
        delay(1000);
      }
      TIMER = 0;
      digitalWrite(GPIO16, HIGH);
      delay(250);
      digitalWrite(GPIO32, HIGH);
      delay(250);
      while (true) {
        if (digitalRead(GPIO1) == HIGH) {
          digitalWrite(GPIO32, LOW);
          delay(250);
          digitalWrite(GPIO16, LOW);
          break;
        }
        continue;
      }
    }
  }

  // HIGH UP
  if (digitalRead(GPIO3) == LOW) {
    delay(200);
    if (digitalRead(GPIO3) == LOW) {
      if (digitalRead(GPIO15) == LOW) {
        digitalWrite(GPIO15, HIGH);
        delay(1000);
      }
      TIMER = 0;
      digitalWrite(GPIO23, HIGH);
      delay(250);
      digitalWrite(GPIO16, HIGH);
      delay(250);
      digitalWrite(GPIO32, HIGH);
      delay(250);
      while (true) {
        if (digitalRead(GPIO3) == HIGH) {
          digitalWrite(GPIO32, LOW);
          delay(250);
          digitalWrite(GPIO16, LOW);
          delay(250);
          digitalWrite(GPIO23, LOW);
          break;
        }
        continue;
      }
    }
  }

  //LOW DOWN
  if (digitalRead(GPIO21) == LOW) {
    delay(200);
    if (digitalRead(GPIO21) == LOW) {
      if (digitalRead(GPIO15) == LOW) {
        digitalWrite(GPIO15, HIGH);
        delay(1000);
      }
      TIMER = 0;
      digitalWrite(GPIO14, HIGH);
      delay(250);
      digitalWrite(GPIO16, HIGH);
      delay(250);
      digitalWrite(GPIO23, HIGH);
      delay(250);
      digitalWrite(GPIO32, HIGH);
      delay(250);
      while (true) {
        if (digitalRead(GPIO21) == HIGH) {
          digitalWrite(GPIO32, LOW);
          delay(250);
          digitalWrite(GPIO23, LOW);
          delay(250);
          digitalWrite(GPIO16, LOW);
          delay(250);
          digitalWrite(GPIO14, LOW);
          break;
        }
        continue;
      }
    }
  }

  // HIGH DOWN
  if (digitalRead(GPIO18) == LOW) {
    delay(200);
    if (digitalRead(GPIO18) == LOW) {
      if (digitalRead(GPIO15) == LOW) {
        digitalWrite(GPIO15, HIGH);
        delay(1000);
      }
      TIMER = 0;
      digitalWrite(GPIO14, HIGH);
      delay(250);
      digitalWrite(GPIO16, HIGH);
      delay(250);
      digitalWrite(GPIO32, HIGH);
      delay(250);
      while (true) {
        if (digitalRead(GPIO18) == HIGH) {
          digitalWrite(GPIO32, LOW);
          delay(500);
          digitalWrite(GPIO16, LOW);
          delay(500);
          digitalWrite(GPIO14, LOW);
          break;
        }
        continue;
      }
    }
  }

  // Reseting TIMER if there was no order before 1minute
  if (TIMER >= 60000) {
    digitalWrite(GPIO15, LOW);
    TIMER = 0;
  }

  // Updating TIMER if there was no order
  delay(200);
  TIMER += 200;
}
