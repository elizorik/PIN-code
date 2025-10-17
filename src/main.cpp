#include <Arduino.h>
#include <string>
#include <iostream>
using namespace std;

const int BUTTON1 = 27;
const int BUTTON2 = 26;
const int BUTTON3 = 25;
const int BUTTON4 = 33;
const int PHOTO_SENSOR = 34;
const int LED = 19;
const int RELAY_IN = 18;
string PINcode = "4231";
int arr[4];
int lastDebounceTime = 0;
int debounceDelay = 200;
int currentIndex = 0;
bool codeChecked = false;


void resetArray() {
  for(int n = 0; n < 4; n++) {
    arr[n] = 0;
  }
  currentIndex = 0;
  codeChecked = false;
}


void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(BUTTON1, INPUT);
  pinMode(BUTTON2, INPUT);
  pinMode(BUTTON3, INPUT);
  pinMode(BUTTON4, INPUT);
  pinMode(RELAY_IN, OUTPUT);
  resetArray();
}


void blink(){
  digitalWrite(LED, LOW);
  delay(1000);
  digitalWrite(LED, HIGH);
  delay(1000);
}


void checkPIN() {
  string enteredPIN = "";
  for(int j = 0; j < 4; j++) {
    enteredPIN += to_string(arr[j]);
  }
  Serial.print("Entered PIN: ");
  Serial.println(enteredPIN.c_str());
  if(enteredPIN == PINcode) {
    int startTime = millis();
    Serial.println("ACCESS GRANTED!");
    while (millis() - startTime < 10000){
      digitalWrite(RELAY_IN, HIGH);
      blink();
    }
    digitalWrite(LED, HIGH);
    digitalWrite(RELAY_IN, LOW);
  } else {
    Serial.println("ACCESS DENIED!");
  }
  resetArray();
}


void loop() {
  int sensorValue = analogRead(PHOTO_SENSOR);
  if (sensorValue > 2000) {
    digitalWrite(RELAY_IN, LOW);
    digitalWrite(LED, HIGH);
    if(millis() - lastDebounceTime > debounceDelay) {
      int pressedButton = 0;
      if(!digitalRead(BUTTON1)) {
        pressedButton = 1;
      } else if(!digitalRead(BUTTON2)) {
        pressedButton = 2;
      } else if(!digitalRead(BUTTON3)) {
        pressedButton = 3;
      } else if(!digitalRead(BUTTON4)) {
        pressedButton = 4;
      }
      if(pressedButton > 0 && currentIndex < 4) {
        arr[currentIndex] = pressedButton;
        Serial.print("Button ");
        Serial.print(pressedButton);
        Serial.print(" in index: ");
        Serial.println(currentIndex);
        currentIndex++;
        lastDebounceTime = millis();
        if(currentIndex == 4) {
          checkPIN();
        }
      }
    }
  } else{
    digitalWrite(RELAY_IN, HIGH);
    digitalWrite(LED, LOW);
  }
}

