
#define TRIG_G 2
#define ECHO_G 3

#define TRIG_C 4
#define ECHO_C 5

#define TRIG_D 6
#define ECHO_D 7

// ====== PINS VIBREURS (L293D) ======
#define VIB_G 8
#define VIB_C 9
#define VIB_D 10

// ====== AUTRES ======
#define BUZZER 18
#define SOS_BTN 19

// ====== PARAMÈTRES ======
#define DIST_DANGER 40
#define DIST_MID 80
#define DIST_LOW 150

#define SOS_TIME 2000  // appui long 2 secondes

// ====== VARIABLES ======
unsigned long sosStart = 0;
bool sosSent = false;

// ====== FONCTION MESURE DISTANCE ======
long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30 ms
  if (duration == 0) return 999; // aucun obstacle

  long distance = duration * 0.034 / 2;
  return distance;
}

// ====== RESET SORTIES ======
void stopAll() {
  digitalWrite(VIB_G, LOW);
  digitalWrite(VIB_C, LOW);
  digitalWrite(VIB_D, LOW);
  digitalWrite(BUZZER, LOW);
}

// ====== SETUP ======
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_G, OUTPUT);
  pinMode(ECHO_G, INPUT);

  pinMode(TRIG_C, OUTPUT);
  pinMode(ECHO_C, INPUT);

  pinMode(TRIG_D, OUTPUT);
  pinMode(ECHO_D, INPUT);

  pinMode(VIB_G, OUTPUT);
  pinMode(VIB_C, OUTPUT);
  pinMode(VIB_D, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  pinMode(SOS_BTN, INPUT_PULLUP);

  stopAll();
  Serial.println("Systeme ceinture haptique demarre");
}

// ====== LOOP ======
void loop() {
  // Lecture distances
  long dG = readDistance(TRIG_G, ECHO_G);
  long dC = readDistance(TRIG_C, ECHO_C);
  long dD = readDistance(TRIG_D, ECHO_D);

  Serial.print("G: "); Serial.print(dG);
  Serial.print(" | C: "); Serial.print(dC);
  Serial.print(" | D: "); Serial.println(dD);

  // Choix obstacle le plus proche
  long dMin = dG;
  int zone = 0; // 0=G, 1=C, 2=D

  if (dC < dMin) { dMin = dC; zone = 1; }
  if (dD < dMin) { dMin = dD; zone = 2; }

  stopAll();

  // ====== LOGIQUE DE VIBRATION ======
  if (dMin <= DIST_LOW && dMin > DIST_MID) {
    vibrate(zone, 200, 800);
  }
  else if (dMin <= DIST_MID && dMin > DIST_DANGER) {
    vibrate(zone, 300, 300);
  }
  else if (dMin <= DIST_DANGER) {
    digitalWrite(BUZZER, HIGH);
    vibrate(zone, 900, 100);
  }

  // ====== GESTION SOS ======
  handleSOS();

  delay(50); // fréquence ~20 Hz
}

// ====== FONCTION VIBRATION ======
void vibrate(int zone, int onTime, int offTime) {
  int pin;

  if (zone == 0) pin = VIB_G;
  else if (zone == 1) pin = VIB_C;
  else pin = VIB_D;

  digitalWrite(pin, HIGH);
  delay(onTime);
  digitalWrite(pin, LOW);
  delay(offTime);
}

// ====== GESTION BOUTON SOS ======
void handleSOS() {
  if (digitalRead(SOS_BTN) == LOW) {
    if (sosStart == 0) sosStart = millis();

    if ((millis() - sosStart) > SOS_TIME && !sosSent) {
      Serial.println("!!! SOS ACTIVE !!!");
      sosSent = true;
    }
  } else {
    sosStart = 0;
    sosSent = false;
  }
}
