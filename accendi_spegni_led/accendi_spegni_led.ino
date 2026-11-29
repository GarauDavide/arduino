int STATUS;
boolean WRITING;

void setup() {
  Serial.begin(9600);
  pinMode(13, INPUT);
  pinMode(12, OUTPUT);
  digitalWrite(12, STATUS);

  STATUS = 0;
  WRITING = 0;
}

void loop() {
  
  int val = digitalRead(13);
  Serial.println(val);
  
  if(val && !WRITING) {
    WRITING = 1;
    STATUS = !STATUS;
    digitalWrite(12, STATUS);
  }

  if(WRITING && !val)
    WRITING = 0;
}
