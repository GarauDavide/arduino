#define VEL_COM = 9600;
#define PIVOT = 256;

/*************************************************************************/
/*** START METHODS *******************************************************/
/*************************************************************************/
void stamp(int green, int red, int yellow) {
  Serial.print(green);
  Serial.print(" : ");
  Serial.print(red);
  Serial.print(" : ");
  Serial.println(yellow);
}

void changeStatus(int green, int red, int yellow) {
  digitalWrite(13, green);
  digitalWrite(12, red);
  digitalWrite(8, yellow);
  stamp(green, red, yellow);
}
/*************************************************************************/
/*** END METHODS *********************************************************/
/*************************************************************************/



void setup() {
  Serial.begin(VEL_COM);
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(8, OUTPUT);
}

void loop() {
  
  int val = analogRead(A0);
  int index_modul = int(val / PIVOT);

  switch(index_modul) {
    case 0: changeStatus(0, 0, 0); break;
    case 1: changeStatus(1, 0, 0); break;
    case 2: changeStatus(1, 1, 0); break;
    case 3: changeStatus(1, 1, 1); break;
    default: Serial.println("Undefined value ...");
  }
}
