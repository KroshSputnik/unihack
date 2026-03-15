#include <LiquidCrystal_I2C.h>
#include <TimeLib.h> 

int buzzer_pin = 10;
int button_mode = 9; 
int button_cycle = 8; 

int mode_chosen = 0;
int alarm_on = 0;
int alarm_hour = 10;
int alarm_minutes = 31;

// Motor A (Left)
const int enA = 13;
const int in1 = 12;
const int in2 = 11;

const int stepsPerRevolution = 200;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {

  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(buzzer_pin, OUTPUT);
  pinMode(button_mode, INPUT_PULLUP);
  pinMode(button_cycle, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  
  setTime(10, 30, 50, 1, 1, 2026);

  Serial.begin(9600);
}

void loop() {
  int button_cycle_state = digitalRead(button_cycle);
  int button_mode_state = digitalRead(button_mode);

  if (button_mode_state == LOW) {
    lcd.clear();
    mode_chosen += 1;
    if (mode_chosen > 2) {
      mode_chosen = 0;
    }
    delay(500);
  }
  
  int hours = hour();
  int minutes = minute();
  int seconds = second();

  if (mode_chosen == 0) {
    if (alarm_hour == hours && alarm_minutes == minutes && alarm_on == 0) {
        lcd.clear();
        digitalWrite(buzzer_pin, HIGH);
        lcd.setCursor(0, 0);
        lcd.print("WAKE UP         "); 
        mode_chosen = 3;
        alarm_on = 1;
    }
    else if (alarm_hour == hours && alarm_minutes == minutes) {
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      lcd.setCursor(0, 0);
      lcd.print("Arduino Clock"); 
      digitalWrite(buzzer_pin, LOW);
    }
    else {
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      digitalWrite(buzzer_pin, LOW);
      lcd.setCursor(0, 0);
      lcd.print("Arduino Clock"); 
      alarm_on = 0;
    }
    display_time(hours, minutes, seconds);
  }
  else if (mode_chosen == 1) {
    lcd.setCursor(0, 0);
    lcd.print("Set Alarm Hours"); 
    display_alarm_time();
    if (button_cycle_state == LOW) {
      alarm_hour += 1;
      if (alarm_hour > 12) alarm_hour = 1;
      delay(500);
    }
  }
  else if (mode_chosen == 2) {
    lcd.setCursor(0, 0);
    lcd.print("Set Alarm Min  "); 
    display_alarm_time();
    if (button_cycle_state == LOW) {
      alarm_minutes += 1;
      if (alarm_minutes >= 60) alarm_minutes = 0;
      delay(200);
    }
  }
  else if (mode_chosen == 3) {
    spinBothMotors();
    display_time(hours, minutes, seconds);
  }
}

void display_time(int hours, int minutes, int seconds) {
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(hours);
  lcd.print(":");
  if (minutes < 10) lcd.print("0");
  lcd.print(minutes);
  lcd.print(":");
  if (seconds < 10) lcd.print("0");
  lcd.print(seconds);
  delay(1000); 
}

void display_alarm_time() {
  lcd.setCursor(0, 1);
  lcd.print("Alarm: ");
  lcd.print(alarm_hour);
  lcd.print(":");
  if (alarm_minutes < 10) lcd.print("0");
  lcd.print(alarm_minutes);
  lcd.print(":00");
}

void spinBothMotors() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  
  // Set speed (0-255)
  analogWrite(enA, 255); 
  delay(2000);
}