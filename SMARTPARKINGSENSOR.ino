
// SMART PARKING SENSOR
// Arduino UNO + HC-SR04 + 2 LEDs + Buzzer

const int trigPin = 2;
const int echoPin = 3;

const int redLED = 8;
const int greenLED = 9;

const int buzzer = 10;

// Parking detection distance in cm
const int parkingDistance = 12;

// Exit distance prevents LED flickering
const int exitDistance = 15;

bool carParked = false;

// Measure distance using ultrasonic sensor
float getDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return 999;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}

// Give two short beeps
void parkingBeep()
{
  for (int i = 0; i < 2; i++)
  {
    digitalWrite(buzzer, HIGH);
    delay(150);

    digitalWrite(buzzer, LOW);
    delay(150);
  }
}

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  // Initially parking space is empty
  digitalWrite(redLED, HIGH);
  digitalWrite(greenLED, LOW);
  digitalWrite(buzzer, LOW);
}

void loop()
{
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Car enters parking zone
  if (!carParked && distance <= parkingDistance)
  {
    carParked = true;

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    parkingBeep();
  }

  // Car leaves parking zone
  if (carParked && distance >= exitDistance)
  {
    carParked = false;

    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

    digitalWrite(buzzer, LOW);
  }

  delay(100);
}
