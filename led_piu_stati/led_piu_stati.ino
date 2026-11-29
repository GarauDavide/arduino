int STATUS_RED;
int STATUS_GREEN;
boolean WRITING;

int CONTATORE;
int STATI;

void changeStatus(int red, int green) {
  digitalWrite(12, red);
  digitalWrite(4, green);
}

void setup() {
  Serial.begin(9600);
  pinMode(13, INPUT);
  pinMode(12, OUTPUT);
  pinMode(4, OUTPUT);

  STATUS_RED = 0;
  STATUS_GREEN = 0;
  WRITING = 0;

  digitalWrite(12, STATUS_RED);
  digitalWrite(4, STATUS_GREEN);

  CONTATORE = 0;
  STATI = 4;
}

void loop() {
  
  int val = digitalRead(13);
  Serial.println(val);
  
  if(val && !WRITING) {
    WRITING = 1;

    int index = CONTATORE % STATI;

    switch(index) {
      case 0: changeStatus(1, 0); break;
      case 1: changeStatus(0, 1); break;
      case 2: changeStatus(1, 1); break;
      case 3: changeStatus(0, 0); break;
      default:
        Serial.print("valore non valido: ");
        Serial.println(index);
    }

    CONTATORE ++;
  }

  if(WRITING && !val)
    WRITING = 0;
}