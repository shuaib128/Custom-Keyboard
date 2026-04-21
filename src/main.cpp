#include <Arduino.h>
#include <Wire.h>

const uint8_t SLAVE_ADDR = 8;

// Master half matrix
const uint8_t ROWS = 2;
const uint8_t COLS = 2;

const uint8_t rowPins[ROWS] = {9, 10};
const uint8_t colPins[COLS] = {4, 5};

const uint8_t ENC_A = 6;
const uint8_t ENC_B = 7;
const uint8_t ENC_SW = 8;

char keymap[ROWS][COLS] = {
  {'A', 'B'},
  {'C', 'D'}
};

bool keyState[ROWS][COLS] = {
  {false, false},
  {false, false}
};

bool comboABLast = false;

int lastEncA = HIGH;
bool lastEncBtn = HIGH;

void setup() {
  Serial.begin(9600);
  delay(1000);

  Wire.begin(); // master

  for (int r = 0; r < ROWS; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  for (int c = 0; c < COLS; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);

  lastEncA = digitalRead(ENC_A);
  lastEncBtn = digitalRead(ENC_SW);

  Serial.println("MASTER started");
}

void scanMatrix() {
  for (int r = 0; r < ROWS; r++) {
    digitalWrite(rowPins[r], LOW);

    for (int c = 0; c < COLS; c++) {
      bool pressed = (digitalRead(colPins[c]) == LOW);

      if (pressed && !keyState[r][c]) {
        Serial.print("Master Pressed: ");
        Serial.println(keymap[r][c]);
      }

      if (!pressed && keyState[r][c]) {
        Serial.print("Master Released: ");
        Serial.println(keymap[r][c]);
      }

      keyState[r][c] = pressed;
    }

    digitalWrite(rowPins[r], HIGH);
  }
}

void checkCombos() {
  bool aPressed = keyState[0][0];
  bool bPressed = keyState[0][1];

  bool comboAB = aPressed && bPressed;

  if (comboAB && !comboABLast) {
    Serial.println("Master Combo: A + B");
  }

  comboABLast = comboAB;
}

void scanMasterEncoder() {
  int currentA = digitalRead(ENC_A);

  if (currentA != lastEncA) {
    if (digitalRead(ENC_B) != currentA) {
      Serial.println("Master ENC_CW");
    } else {
      Serial.println("Master ENC_CCW");
    }
  }

  lastEncA = currentA;

  bool currentBtn = digitalRead(ENC_SW);

  if (lastEncBtn == HIGH && currentBtn == LOW) {
    Serial.println("Master ENC_BTN");
  }

  lastEncBtn = currentBtn;
}

void pollSlave() {
  Wire.requestFrom(SLAVE_ADDR, (uint8_t)1);

  if (Wire.available()) {
    char e = Wire.read();

    if (e == 'K') {
      Serial.println("Slave Key Pressed");
    } else if (e == 'R') {
      Serial.println("Slave Key Released");
    } else if (e == '>') {
      Serial.println("Slave ENC_CW");
    } else if (e == '<') {
      Serial.println("Slave ENC_CCW");
    } else if (e == 'B') {
      Serial.println("Slave ENC_BTN");
    }
  }
}

void loop() {
  scanMatrix();
  checkCombos();
  scanMasterEncoder();
  pollSlave();
  delay(5);
}


// #include <Arduino.h>
// #include <Wire.h>

// const uint8_t SLAVE_ADDR = 8;

// // One key on this half
// const uint8_t ROW_PIN = 9;
// const uint8_t COL_PIN = 4;

// // Encoder on this half
// const uint8_t ENC_A = 6;
// const uint8_t ENC_B = 7;
// const uint8_t ENC_SW = 8;

// bool lastKeyState = false;

// int lastEncA = HIGH;
// bool lastEncBtn = HIGH;

// volatile char eventToSend = 'N';

// void setEvent(char e) {
//   if (eventToSend == 'N') {
//     eventToSend = e;
//   }
// }

// void requestEvent() {
//   Wire.write(eventToSend);
//   eventToSend = 'N';
// }

// void setup() {
//   Wire.begin(SLAVE_ADDR);
//   Wire.onRequest(requestEvent);

//   pinMode(ROW_PIN, OUTPUT);
//   digitalWrite(ROW_PIN, HIGH);

//   pinMode(COL_PIN, INPUT_PULLUP);

//   pinMode(ENC_A, INPUT_PULLUP);
//   pinMode(ENC_B, INPUT_PULLUP);
//   pinMode(ENC_SW, INPUT_PULLUP);

//   lastEncA = digitalRead(ENC_A);
//   lastEncBtn = digitalRead(ENC_SW);
// }

// void scanKey() {
//   digitalWrite(ROW_PIN, LOW);
//   delayMicroseconds(5);

//   bool pressed = (digitalRead(COL_PIN) == LOW);

//   if (pressed && !lastKeyState) {
//     setEvent('K');   // key pressed
//   }

//   if (!pressed && lastKeyState) {
//     setEvent('R');   // key released
//   }

//   lastKeyState = pressed;
//   digitalWrite(ROW_PIN, HIGH);
// }

// void scanEncoder() {
//   int currentA = digitalRead(ENC_A);

//   if (currentA != lastEncA) {
//     if (digitalRead(ENC_B) != currentA) {
//       setEvent('>');   // CW
//     } else {
//       setEvent('<');   // CCW
//     }
//   }

//   lastEncA = currentA;

//   bool currentBtn = digitalRead(ENC_SW);

//   if (lastEncBtn == HIGH && currentBtn == LOW) {
//     setEvent('B');   // button
//   }

//   lastEncBtn = currentBtn;
// }

// void loop() {
//   scanKey();
//   scanEncoder();
//   delay(2);
// }