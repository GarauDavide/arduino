constexpr int DPIN_START = 2;
constexpr int DPIN_END = 4;
constexpr int PIN_COUNT  = DPIN_END - DPIN_START + 1;
const int sensorPin = A0;
const float baselineTemp = 17;

/* METHODS DECLARATION *****************************************************/
void updateStatus(const int (&statuties)[PIN_COUNT], int start, int end);
void stamp(String message, float value, bool textWrap);
/***************************************************************************/

void setup() {
  Serial.begin(9600);

  for(int i = DPIN_START; i <= DPIN_END; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, 0);
  }
}

void loop() {
  float sensor = analogRead(A0);
  stamp("Sensor: ", sensor, false);

  /*
    Calculate the Voltage -> 1024:sensor = 5:x -> x = (5 * sensor) / 1024
  */
  float voltage = (5.0 * sensor) / 1024;
  stamp(", voltage: ", voltage, false);

  float temperature = (voltage - 0.5) * 100.0;
  stamp(", temperature: ", temperature, true);

  if(temperature < baselineTemp)
    updateStatus({0, 0, 0}, DPIN_START, DPIN_END);
  else if(temperature >= baselineTemp+2 && temperature <= baselineTemp+4)
    updateStatus({1, 0, 0}, DPIN_START, DPIN_END);
  else if(temperature >= baselineTemp+4 && temperature <= baselineTemp+6)
    updateStatus({1, 1, 0}, DPIN_START, DPIN_END);
  else if(temperature >= baselineTemp+6)
    updateStatus({1, 1, 1}, DPIN_START, DPIN_END);

  delay(1000);
}



/* METHODS DEFINITION *******************************************************/
void updateStatus(const int (&statuties)[PIN_COUNT], int start, int end) {
  for(int i = start; i <= end; i++)
    digitalWrite(i, statuties[i - start]);
}

void stamp(String message, float value, bool textWrap) {
  Serial.print(message);
  if(textWrap) Serial.println(value);
  else Serial.print(value);
}
/***************************************************************************/
