// C++ code
// Minor Project: Automatic Temperature-Based Fan Speed Control
// Platform: Arduino UNO + TMP36 + PN2222 NPN PWM Driver (Tinkercad)

const int TEMP_PIN = A0;  // Analog input pin connected to TMP36 Vout
const int FAN_PIN  = 9;   // PWM-capable digital pin driving the transistor base via 1 kOhm resistor

void setup()
{
  pinMode(TEMP_PIN, INPUT);   // Configure A0 as analog sensor input
  pinMode(FAN_PIN, OUTPUT);   // Configure D9 as PWM output for fan control
  Serial.begin(9600);         // Initialize UART Serial Monitor at 9600 baud
}

void loop()
{
  // Read 10-bit ADC value (0 to 1023) from TMP36
  int value = analogRead(TEMP_PIN);

  // Convert ADC reading to voltage assuming a 5.0 V reference
  float voltage = (value * 5.0) / 1023.0;

  // Convert TMP36 output voltage to Celsius (500 mV offset at 0 C, 10 mV/C scale)
  float temperature = (voltage - 0.5) * 100;

  // Default PWM duty cycle (0 to 255)
  int pwm = 0;

  // Select fan speed tier based on temperature thresholds
  if (temperature >= 35) {
    pwm = 255;                // Full speed (>= 35 C)
  }
  else if (temperature < 25) {
    pwm = 0;                  // Fan OFF (< 25 C)
  }
  else {
    pwm = 150;                // Medium speed (25 C to < 35 C)
  }

  // Apply PWM signal to control DC motor speed
  analogWrite(FAN_PIN, pwm);

  // Log temperature and active PWM value to Serial Monitor
  Serial.print("temperature = ");
  Serial.print(temperature);
  Serial.println(" C");
  Serial.print("pwm = ");
  Serial.println(pwm);

  delay(500);                 // Wait 500 ms before the next sample
}