int semaforo[] = {13, 8, 12};
int secondsDelay[] = {10, 15, 4};
String colori[] = {"ROSSO", "VERDE", "GIALLO"};

int CONTATORE = 0;

void stamp(int index) {
  Serial.print("colore: ");
  Serial.println(colori[index]);
}

void setup() {
  Serial.begin(9600);
  
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(8, OUTPUT);

  digitalWrite(13, LOW);
  digitalWrite(12, LOW);
  digitalWrite(8, LOW);
}

void loop() {

  int colore = CONTATORE % 3;
  digitalWrite(semaforo[colore], HIGH);

  stamp(colore);

  for(int i = 0; i < secondsDelay[colore]; i++)
    delay(1000);
  
  digitalWrite(semaforo[colore], LOW);
  CONTATORE ++;
}
