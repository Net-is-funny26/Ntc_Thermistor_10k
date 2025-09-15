// Temperature Controlled Fan (LED as Fan) using Software PWM on D13
// Task: Control fan speed based on NTC temperature

const int sensorPin = A0;   // 10k NTC on A0
const int fanPin = 13;      // Fan (LED) on D13

// Steinhart–Hart constants for 10k NTC
const float BETA = 3950;    // Beta value
const float R0 = 10000;     // Resistance at 25 °C
const float T0 = 298.15;    // 25 °C in Kelvin

int dutyCycle = 0; // Fan duty cycle (0–100%)

void setup() {
  Serial.begin(9600);
  pinMode(fanPin, OUTPUT);
}

void loop() {
  int analogValue = analogRead(sensorPin);

  // Convert ADC to resistance
  float R = 10000.0 * (1023.0 / analogValue - 1.0);

  // Convert resistance to temperature
  float temperatureK = 1.0 / (1.0/T0 + (1.0/BETA) * log(R / R0));
  float temperatureC = temperatureK - 273.15;

  // Decide fan duty cycle
  if (temperatureC < 25) {
    dutyCycle = 0;   // Fan OFF
  } else if (temperatureC < 30) {
    dutyCycle = 50;  // Fan 50% speed
  } else {
    dutyCycle = 100; // Fan full speed
  }

  // --- Software PWM on pin D13 ---
  for (int i = 0; i < 100; i++) {
    if (i < dutyCycle) {
      digitalWrite(fanPin, HIGH);
    } else {
      digitalWrite(fanPin, LOW);
    }
    delayMicroseconds(100); // ~100Hz PWM frequency
  }

  // Print status
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.print(" °C | Fan State: ");
  if (dutyCycle == 0) Serial.println("OFF");
  else if (dutyCycle == 50) Serial.println("50% Speed");
  else Serial.println("100% Speed");
}
