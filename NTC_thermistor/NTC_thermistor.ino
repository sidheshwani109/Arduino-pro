 This sketch reads the temperature from a 10k NTC thermistor connected to pin A0.
  It controls the speed of a "fan" (simulated by an LED on pin 9) based on the temperature.
  - Temp < 25°C: Fan is OFF
  - 25°C <= Temp < 30°C: Fan is at 50% speed
  - Temp >= 30°C: Fan is at 100% speed

  The current temperature and fan status are printed to the Serial Monitor.
*/

// Pin Assignments
const int SENSOR_PIN = A0; // Analog pin for the NTC thermistor
const int FAN_PIN = 9;     // PWM pin for the fan/LED

// Thermistor calculation constants
// These are specific to a typical 10k NTC thermistor.
const float NOMINAL_RESISTANCE = 10000.0; // Resistance at nominal temperature (10kΩ)
const float NOMINAL_TEMPERATURE = 25.0;   // Nominal temperature in Celsius
const float B_COEFFICIENT = 3950.0;       // The beta coefficient of the thermistor (usually 3000-4000)
const float SERIES_RESISTOR = 10000.0;    // The value of the other resistor in the voltage divider (10kΩ)

void setup() {
  // Start serial communication at 9600 bps for debugging
  Serial.begin(9600);
  
  // Set the fan pin as an output
  pinMode(FAN_PIN, OUTPUT);
}

void loop() {
  // 1. Read the raw analog value from the sensor
  int adcValue = analogRead(SENSOR_PIN);

  // 2. Calculate the resistance of the thermistor
  // Formula derived from the voltage divider rule
  float resistance = SERIES_RESISTOR * ((1023.0 / adcValue) - 1.0);

  // 3. Calculate the temperature in Celsius using the Steinhart-Hart equation (simplified B-parameter version)
  float steinhart;
  steinhart = resistance / NOMINAL_RESISTANCE;     // (R/Ro)
  steinhart = log(steinhart);                      // ln(R/Ro)
  steinhart /= B_COEFFICIENT;                      // 1/B * ln(R/Ro)
  steinhart += 1.0 / (NOMINAL_TEMPERATURE + 273.15); // + 1/To
  steinhart = 1.0 / steinhart;                     // Invert
  float temperatureC = steinhart - 273.15;         // Convert from Kelvin to Celsius

  // 4. Control the fan speed based on the temperature
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.print(" C, ");

  if (temperatureC < 25.0) {
    // Fan OFF
    analogWrite(FAN_PIN, 0); // 0% duty cycle
    Serial.println("Fan State: OFF");
  } else if (temperatureC >= 25.0 && temperatureC < 30.0) {
    // Fan at 50% speed
    analogWrite(FAN_PIN, 127); // ~50% duty cycle (127 out of 255)
    Serial.println("Fan State: 50% Speed");
  } else { // temperatureC >= 30.0
    // Fan at 100% speed
    analogWrite(FAN_PIN, 255); // 100% duty cycle
    Serial.println("Fan State: 100% Speed");
  }

  // Wait for a second before taking the next reading
  delay(1000);
}