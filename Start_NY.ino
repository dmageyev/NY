#define PIEZO_PIN 2
#define COLOR_PIN_R 3
#define COLOR_PIN_G 4
#define COLOR_PIN_B 5
#define LED1_PIN 6
#define LED2_PIN 7
#define LED3_PIN 8
#define LED4_PIN 9
#define LED5_PIN 10
#define LED6_PIN 11
#define LED7_PIN 12
#define LED8_PIN 13

#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_D5 587
#define NOTE_E5 659
#define NOTE_F5 698
#define NOTE_G5 784
#define NOTE_A5 880
#define NOTE_B5 988
#define NOTE_C6 1047
#define REST 0

const int melody[] = {
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5,
  NOTE_E5,
  REST, REST,

  NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5,
  NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_D5, NOTE_D5, NOTE_D5,
  NOTE_E5, NOTE_G5, REST,

  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5,
  NOTE_E5,
  REST, REST,

  NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5,
  NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_D5, NOTE_D5, NOTE_E5,
  NOTE_D5, NOTE_G5, REST
};

const int noteDuration[] = {
  300, 300, 300,
  300, 300, 300,
  300, 300, 300, 300,
  600,
  200, 200,

  200, 200, 200, 200,
  300, 300, 300, 300,
  300, 200, 200, 200,
  300, 600, 200,

  300, 300, 300,
  300, 300, 300,
  300, 300, 300, 300,
  600,
  200, 200,

  200, 200, 200, 200,
  300, 300, 300, 300,
  300, 200, 200, 200,
  300, 600, 200
};






const int melodyLength = sizeof(melody) / sizeof(melody[0]);

int ledPins[] = {LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN, LED5_PIN, LED6_PIN, LED7_PIN, LED8_PIN};
const int numLeds = 8;







void turnOffAllLEDs() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }
  digitalWrite(COLOR_PIN_R, LOW);
  digitalWrite(COLOR_PIN_G, LOW);
  digitalWrite(COLOR_PIN_B, LOW);
}

void playMelodyWithLights() {
  for (int i = 0; i < melodyLength; i++) {
    int frequency = melody[i];
    int duration = noteDuration[i];
    int ledNumber = i % numLeds;

    updateLEDEffect(frequency, i);

    if (frequency != REST) {
      tone(PIEZO_PIN, frequency, duration);
    }

    delay(duration + 50);

    // Ефект вимикання LED відповідно до положення клавіші ноти
    if (frequency != REST) {
      turnOffEffectByKeyPosition(ledNumber);
    }
  }

  noTone(PIEZO_PIN);
  turnOffAllLEDs();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIEZO_PIN, OUTPUT);
  pinMode(COLOR_PIN_R, OUTPUT);
  pinMode(COLOR_PIN_G, OUTPUT);
  pinMode(COLOR_PIN_B, OUTPUT);

  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  digitalWrite(COLOR_PIN_R, LOW);
  digitalWrite(COLOR_PIN_G, LOW);
  digitalWrite(COLOR_PIN_B, LOW);

  Serial.println("Налаштування завершено!");
}

void loop() {
  playMelodyWithLights();
  delay(2000);
}

