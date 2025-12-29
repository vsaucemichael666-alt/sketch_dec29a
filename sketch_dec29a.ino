#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int photoPin = A0;
int redLed = 10;
int piezoPin = 9;

int leds[] = {11, 12, 13, A1, A2};
int ledsCount = 5;

int lightLevel;
int timeLeft;


int melody[] = {
  330, 330, 330, 330, 330, 330, 330, 392, 262, 294, 330,
  349, 349, 349, 349, 349, 330, 330, 330, 330, 330, 294, 294, 330, 294, 392
};

int duration[] = {
  300, 300, 600, 300, 300, 600, 300, 300, 300, 300, 600,
  300, 300, 600, 300, 300, 300, 300, 600, 300, 300, 300, 300, 300, 300, 600
};

const char* lyrics[] = {
  "JINGLE", "BELLS", "JINGLE",
  "BELLS", "JINGLE", "BELLS",
  "JINGLE", "ALL", "THE", "WAY", "",
  "OH", "WHAT", "FUN", "",
  "IT", "IS", "TO", "RIDE",
  "IN", "A", "ONE", "HORSE", "SLEIGH"
};
int notesCount = 27;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(redLed, OUTPUT);
  pinMode(piezoPin, OUTPUT);

  for (int i = 0; i < ledsCount; i++) {
    pinMode(leds[i], OUTPUT);
  }

  lcd.setCursor(0, 0);
  lcd.print("Laser ON");
  lcd.setCursor(0, 1);
  lcd.print("Waiting...");
}

void loop() {
  lightLevel = analogRead(photoPin);



  Serial.println(lightLevel);
  delay(200);

  if (lightLevel > 400) {

    timeLeft = 5;

    while (timeLeft > 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Countdown:");
      lcd.setCursor(0, 1);
      lcd.print(timeLeft);

      digitalWrite(redLed, HIGH);
      tone(piezoPin, 1000);
      delay(300);
      digitalWrite(redLed, LOW);
      noTone(piezoPin);
      delay(700);

      timeLeft--;
    }

    

   


    for (int i = 0; i < notesCount; i++) {
      int r = random(0, ledsCount);          
      digitalWrite(leds[r], HIGH);
      lcd.clear();
      lcd.print(lyrics[i]);
      tone(piezoPin, melody[i]);
      delay(duration[i]);

      digitalWrite(leds[r], LOW);
      noTone(piezoPin);
      delay(50);
    }


    for (int i = 0; i < ledsCount; i++) digitalWrite(leds[i], HIGH);
    tone(piezoPin, 1500);
    delay(6000);
    noTone(piezoPin);
    for (int i = 0; i < ledsCount; i++) digitalWrite(leds[i], LOW);

    while (1); 
  }
}
