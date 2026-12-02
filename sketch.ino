
#include <DHT.h>
#include <WiFi.h>
#include <ThingSpeak.h>

WiFiClient client;

// WiFi and ThingSpeak Configuration
const char* SSID = "Wokwi-GUEST";
const char* PASSWORD = "";
const char* API_KEY = "YOUR_WRITE_API_KEY";

unsigned long channelID = 0; // Enter your ThingSpeak Channel ID

// Pin Configuration
const int DHTPIN = 13;
const int RED_LED = 14;
const int YELLOW_LED = 26;
const int GREEN_LED = 25;
const int BUZZER = 27;

DHT dht(DHTPIN, DHT22);

// Machine States
enum MachineState {
  NORMAL,
  WARNING,
  CRITICAL,
  SENSOR_ERROR
};

MachineState currentState = NORMAL;

// Hysteresis Thresholds
const float WARNING_ON = 28.0;
const float WARNING_OFF = 26.0;
const float CRITICAL_ON = 35.0;
const float CRITICAL_OFF = 33.0;

// Timing Configuration
unsigned long previousMillis = 0;
const unsigned long interval = 2000;

unsigned long previousUpload = 0;
const unsigned long uploadInterval = 20000;

// Circular Buffer
const int BUFFER_SIZE = 10;

float temperatureBuffer[BUFFER_SIZE];
float humidityBuffer[BUFFER_SIZE];

int bufferIndex = 0;
int sampleCount = 0;

// Add Sensor Measurements
void addSample(float temp, float hum) {
  temperatureBuffer[bufferIndex] = temp;
  humidityBuffer[bufferIndex] = hum;

  bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;

  if (sampleCount < BUFFER_SIZE) {
    sampleCount++;
  }
}

// Moving Average Temperature
float getAverageTemperature() {
  if (sampleCount == 0) {
    return NAN;
  }

  float sum = 0;

  for (int i = 0; i < sampleCount; i++) {
    sum += temperatureBuffer[i];
  }

  return sum / sampleCount;
}

// Moving Average Humidity
float getAverageHumidity() {
  if (sampleCount == 0) {
    return NAN;
  }

  float sum = 0;

  for (int i = 0; i < sampleCount; i++) {
    sum += humidityBuffer[i];
  }

  return sum / sampleCount;
}

// Heuristic Environmental Risk Score
int calculateRiskScore(float temp, float avgTemp, float hum) {

  if (isnan(temp) || isnan(avgTemp) || isnan(hum)) {
    return -1;
  }

  float temperatureRisk =
    constrain((temp - 25.0) * 4.0, 0.0, 40.0);

  float averageRisk =
    constrain((avgTemp - 25.0) * 3.0, 0.0, 30.0);

  float humidityRisk =
    constrain((hum - 50.0) * 0.5, 0.0, 20.0);

  float increaseRisk =
    constrain((temp - avgTemp) * 2.0, 0.0, 10.0);

  return round(
    temperatureRisk +
    averageRisk +
    humidityRisk +
    increaseRisk
  );
}

// State Machine with Hysteresis
MachineState getMachineState(float temp, float hum) {

  if (isnan(temp) || isnan(hum)) {
    return SENSOR_ERROR;
  }

  if (temp >= CRITICAL_ON) {
    return CRITICAL;
  }

  if (currentState == CRITICAL &&
      temp > CRITICAL_OFF) {
    return CRITICAL;
  }

  if (temp >= WARNING_ON) {
    return WARNING;
  }

  if ((currentState == WARNING ||
       currentState == CRITICAL) &&
      temp > WARNING_OFF) {
    return WARNING;
  }

  return NORMAL;
}

// LED and Buzzer Control
void applyMachineState(MachineState state) {

  digitalWrite(GREEN_LED, state == NORMAL);

  digitalWrite(YELLOW_LED, state == WARNING);

  digitalWrite(
    RED_LED,
    state == CRITICAL || state == SENSOR_ERROR
  );

  if (state == CRITICAL) {
    tone(BUZZER, 1000);
  } else {
    noTone(BUZZER);
  }
}

// State Name
const char* getStateName(MachineState state) {

  switch (state) {

    case NORMAL:
      return "NORMAL";

    case WARNING:
      return "WARNING";

    case CRITICAL:
      return "CRITICAL";

    case SENSOR_ERROR:
      return "SENSOR ERROR";

    default:
      return "UNKNOWN";
  }
}

// ThingSpeak Cloud Integration
void sendToThingSpeak(
  float temp,
  float hum,
  float avgTemp,
  float avgHum,
  int risk,
  MachineState state
) {

  Serial.println("====================");
  Serial.println("Starting data upload...");

  if (channelID == 0 ||
      strcmp(API_KEY, "YOUR_WRITE_API_KEY") == 0) {

    Serial.println("ThingSpeak credentials not configured.");
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi connection error.");
    WiFi.reconnect();
    return;
  }

  if (isnan(temp) ||
      isnan(hum) ||
      isnan(avgTemp) ||
      isnan(avgHum) ||
      risk < 0) {

    Serial.println("Invalid sensor data.");
    return;
  }

  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.setField(3, avgTemp);
  ThingSpeak.setField(4, avgHum);
  ThingSpeak.setField(5, risk);
  ThingSpeak.setField(6, (int)state);

  int result = ThingSpeak.writeFields(
    channelID,
    API_KEY
  );

  Serial.print("ThingSpeak response code: ");
  Serial.println(result);

  if (result == 200) {

    Serial.println("Data uploaded successfully!");

  } else {

    Serial.println("Data upload failed.");
  }

  Serial.println("====================");
}

// System Initialization
void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  applyMachineState(currentState);

  Serial.println("Smart Environmental Monitoring System");
  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(SSID, PASSWORD, 6);

  ThingSpeak.begin(client);
}

// Main Program
void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read Sensor Data
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Store Valid Measurements
    if (!isnan(temperature) && !isnan(humidity)) {

      addSample(temperature, humidity);
    }

    // Calculate Moving Averages
    float avgTemp = getAverageTemperature();
    float avgHum = getAverageHumidity();

    // Calculate Risk Score
    int riskScore = calculateRiskScore(
      temperature,
      avgTemp,
      humidity
    );

    // Update Machine State
    currentState = getMachineState(
      temperature,
      humidity
    );

    applyMachineState(currentState);

    // Serial Monitor Output
    Serial.println("--------------------");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Average Temperature: ");
    Serial.print(avgTemp);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Average Humidity: ");
    Serial.print(avgHum);
    Serial.println(" %");

    Serial.print("Machine State: ");
    Serial.println(getStateName(currentState));

    Serial.print("Risk Score: ");

    if (riskScore == -1) {

      Serial.println("SENSOR ERROR");

    } else {

      Serial.print(riskScore);
      Serial.println("/100");

      if (riskScore >= 70) {

        Serial.println("HIGH RISK");

      } else if (riskScore >= 40) {

        Serial.println("MEDIUM RISK");

      } else {

        Serial.println("LOW RISK");
      }
    }

    Serial.print("Stored Samples: ");
    Serial.print(sampleCount);
    Serial.println("/10");

    Serial.print("Next Buffer Index: ");
    Serial.println(bufferIndex);

    Serial.print("WiFi: ");

    if (WiFi.status() == WL_CONNECTED) {

      Serial.println("CONNECTED");

    } else {

      Serial.println("NOT CONNECTED");
    }

    // Periodic Cloud Upload
    if (currentMillis - previousUpload >= uploadInterval) {

      previousUpload = currentMillis;

      sendToThingSpeak(
        temperature,
        humidity,
        avgTemp,
        avgHum,
        riskScore,
        currentState
      );
    }

    Serial.println("--------------------");
  }
}
