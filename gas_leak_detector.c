#include <Servo.h>

int gasSensor = A0;     // MQ gas sensor
int buzzer = 8;         // Buzzer pin
int exhaustFan = 7;     // Relay/Fan pin
int servoPin = 9;       // Servo motor pin

int gasValue = 0;
int threshold = 400;    // Change based on your sensor value

Servo gasServo;

void setup() {
    Serial.begin(9600);

    pinMode(buzzer, OUTPUT);
    pinMode(exhaustFan, OUTPUT);

    gasServo.attach(servoPin);

    digitalWrite(buzzer, LOW);
    digitalWrite(exhaustFan, LOW);

    gasServo.write(0); // Normal position
}

void loop() {
    gasValue = analogRead(gasSensor);

    Serial.print("Gas Value: ");
    Serial.println(gasValue);

    if (gasValue > threshold) {
        digitalWrite(buzzer, HIGH);       // Buzzer ON
        digitalWrite(exhaustFan, HIGH);   // Fan ON
        gasServo.write(90);               // Close gas regulator
        Serial.println("Gas Leak Detected!");
    }
    else {
        digitalWrite(buzzer, LOW);        // Buzzer OFF
        digitalWrite(exhaustFan, LOW);    // Fan OFF
        gasServo.write(0);                // Normal position
        Serial.println("Safe");
    }

    delay(1000);
}
