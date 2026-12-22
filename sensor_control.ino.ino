#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin configuration
#define MQ2_PIN 34
#define LED_PIN 18
#define BUZZER_PIN 19

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pollution thresholds (ADC values)
const int HIGH_LIMIT = 1800;
const int SAFE_LIMIT = 1600;

// Sensor reading interval
unsigned long previousTime = 0;
const unsigned long interval = 1000;

// Alarm status
bool pollutionAlert = false;

void setup() {

  Serial.begin(115200);

  // Initialize I2C LCD
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Configure outputs
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("INDUSTRIAL AIR");

  lcd.setCursor(0, 1);
  lcd.print("MONITORING SYS");

  delay(2000);
  lcd.clear();
}

void loop() {

  unsigned long currentTime = millis();

  // Read sensor every 1 second
  if (currentTime - previousTime >= interval) {

    previousTime = currentTime;

    // Read MQ2 analog value
    int pollutionValue = analogRead(MQ2_PIN);

    // Display sensor measurement
    lcd.setCursor(0, 0);
    lcd.print("AIR VALUE: ");
    lcd.print(pollutionValue);
    lcd.print("    ");

    Serial.print("Air Sensor Value: ");
    Serial.println(pollutionValue);

    // Activate alarm
    if (pollutionValue >= HIGH_LIMIT) {
      pollutionAlert = true;
    }

    // Deactivate alarm after reading reduces
    else if (pollutionValue <= SAFE_LIMIT) {
      pollutionAlert = false;
    }

    // Control outputs
    if (pollutionAlert) {

      digitalWrite(LED_PIN, HIGH);
      tone(BUZZER_PIN, 2000);

      lcd.setCursor(0, 1);
      lcd.print("POLLUTION HIGH!");

      Serial.println("WARNING: HIGH POLLUTION");

    }

    else {

      digitalWrite(LED_PIN, LOW);
      noTone(BUZZER_PIN);

      lcd.setCursor(0, 1);
      lcd.print("STATUS: NORMAL ");

      Serial.println("AIR LEVEL NORMAL");

    }
  }
}

