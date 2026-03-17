#include <Servo.h>
#include <Oscillator.h>
#include <EEPROM.h>

#define N_SERVOS 4
#define INTERVALTIME 10.0

#define PIN_RR 5
#define PIN_RL 4
#define PIN_YR 3
#define PIN_YL 2

#define TRIM_RR  7
#define TRIM_RL  4
#define TRIM_YR  4
#define TRIM_YL -7

#define SERVO_MIN 25
#define SERVO_MAX 155

#define DANCE_DURATION 240000UL  // 4 minutos

Oscillator servo[N_SERVOS];

int t = 495;
double pause = 0;

volatile bool stopDance = false;
unsigned long danceStartTime = 0;

// ---------------- SEGURANÇA ----------------
int safeAngle(int angle) {
  if (angle < SERVO_MIN) return SERVO_MIN;
  if (angle > SERVO_MAX) return SERVO_MAX;
  return angle;
}

// ---------------- SERIAL ----------------
char readCommand() {
  char cmd = 0;
  while (Serial.available()) {
    cmd = Serial.read();
  }
  return cmd;
}

void checkStopCommand() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'X') stopDance = true;
  }
}

// ---------------- PROTÓTIPOS ----------------
void oscillate(int A[], int O[], int T, double phase_diff[]);
void moveNServos(int time, int newPosition[]);
void goingUp(int tempo);
void primera_parte();
void segunda_parte();
void lateral_fuerte(boolean side, int tempo);
void drunk(int tempo);
void noGravity(int tempo);
void kickLeft(int tempo);
void kickRight(int tempo);
void walk(int steps, int T);
void backyard(int steps, int T);
void moonWalkLeft(int steps, int T);
void moonWalkRight(int steps, int T);
void crusaito(int steps, int T);
void swing(int steps, int T);
void upDown(int steps, int T);
void flapping(int steps, int T);
void jump(int steps, int T);
void dance();

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);

  servo[0].attach(PIN_RR);
  servo[1].attach(PIN_RL);
  servo[2].attach(PIN_YR);
  servo[3].attach(PIN_YL);

  servo[0].SetTrim(TRIM_RR);
  servo[1].SetTrim(TRIM_RL);
  servo[2].SetTrim(TRIM_YR);
  servo[3].SetTrim(TRIM_YL);

  for (int i = 0; i < 4; i++)
    servo[i].SetPosition(90);
}

// ---------------- LOOP ----------------
void loop() {
  if (!Serial.available()) return;

  char c = readCommand();

  if (c == 'X') {
    stopDance = true;
    for (int i = 0; i < 4; i++) servo[i].SetPosition(90);
    return;
  }

  if (c == 'K') {
    stopDance = false;
    danceStartTime = millis();
    while (!stopDance && millis() - danceStartTime < DANCE_DURATION) {
      checkStopCommand();
      dance();
    }
    for (int i = 0; i < 4; i++) servo[i].SetPosition(90);
  }

  else if (c == 'M') moonWalkLeft(3, t * 2);    // moonwalk real
  else if (c == 'C') crusaito(2, t * 4);        // crusaito real
  else if (c == 'F') flapping(3, t / 2);        // flapping real
  else if (c == 'S') swing(3, t * 2);           // swing real
  else if (c == 'J') jump(2, t / 2);            // pular real
  else if (c == 'W') walk(3, t * 2);            // andar real
}

// ---------------- COREOGRAFIA ----------------
void dance() {
  if (stopDance) return;
  primera_parte();
  if (stopDance) return;
  segunda_parte();
  if (stopDance) return;
  moonWalkLeft(4, t * 2);
  moonWalkRight(4, t * 2);
  if (stopDance) return;
  crusaito(1, t * 8);
  if (stopDance) return;
  for (int i = 0; i < 16; i++) {
    if (stopDance) return;
    flapping(1, t / 4);
    delay(3 * t / 4);
  }
}

// ---------------- BASE ----------------
unsigned long final_time;
unsigned long interval_time;
int iteration;
float increment[N_SERVOS];
int oldPosition[] = {90, 90, 90, 90};

void oscillate(int A[], int O[], int T, double phase_diff[]) {
  for (int i = 0; i < 4; i++) {
    servo[i].SetA(A[i]);
    servo[i].SetO(O[i]);
    servo[i].SetT(T);
    servo[i].SetPh(phase_diff[i]);
  }
  unsigned long ref = millis();
  while (millis() - ref < T) {
    checkStopCommand();
    if (stopDance) return;
    for (int i = 0; i < 4; i++) servo[i].refresh();
  }
}

void moveNServos(int time, int newPosition[]) {
  for (int i = 0; i < 4; i++) {
    newPosition[i] = safeAngle(newPosition[i]);
    increment[i] = (newPosition[i] - oldPosition[i]) / (time / INTERVALTIME);
  }
  final_time = millis() + time;
  iteration = 1;
  while (millis() < final_time) {
    checkStopCommand();
    if (stopDance) return;
    interval_time = millis() + INTERVALTIME;
    while (millis() < interval_time) {
      for (int i = 0; i < 4; i++) 
        servo[i].SetPosition(safeAngle(oldPosition[i] + iteration * increment[i]));
    }
    iteration++;
  }
  for (int i = 0; i < 4; i++) oldPosition[i] = newPosition[i];
}

// ---------------- FUNÇÕES ----------------
void goingUp(int tempo){ pause=millis(); int p[]={90,90,90,90}; moveNServos(tempo,p); while(millis()<pause+8*t){checkStopCommand(); if(stopDance)return;} }
void lateral_fuerte(boolean s,int tempo){ int p[]={90,90,90,90}; if(s)p[0]=40; else p[1]=140; moveNServos(tempo,p); }
void primera_parte(){ for(int i=0;i<2;i++){ if(stopDance)return; lateral_fuerte(true,t/2); lateral_fuerte(false,t/2);} }
void segunda_parte(){ drunk(t*2); drunk(t*2); }
void drunk(int tempo){ int p1[]={60,70,90,90}; int p2[]={110,120,90,90}; moveNServos(tempo/2,p1); moveNServos(tempo/2,p2); }
void noGravity(int tempo){ int p[]={120,140,90,90}; moveNServos(tempo,p); }
void kickLeft(int tempo){ int p[]={50,70,90,90}; moveNServos(tempo,p); }
void kickRight(int tempo){ int p[]={110,130,90,90}; moveNServos(tempo,p); }

// --- MOVIMENTOS REAIS ---
void walk(int s,int T){ for(int i=0;i<s;i++){ if(stopDance)return; kickLeft(T); kickRight(T); } }
void moonWalkLeft(int s,int T){ for(int i=0;i<s;i++){ if(stopDance)return; kickRight(T); kickLeft(T); } }
void moonWalkRight(int s,int T){ for(int i=0;i<s;i++){ if(stopDance)return; kickLeft(T); kickRight(T); } }
void crusaito(int s,int T){ for(int i=0;i<s;i++){ if(stopDance)return; lateral_fuerte(true,T); lateral_fuerte(false,T); } }
void swing(int s,int T){ int A[]={25,25,0,0}; int O[]={0,0,0,0}; double P[]={0,PI,0,0}; for(int i=0;i<s;i++){ if(stopDance)return; oscillate(A,O,T,P); } }
void upDown(int s,int T){ int A[]={0,0,20,20}; int O[]={0,0,0,0}; double P[]={0,0,0,PI}; for(int i=0;i<s;i++){ if(stopDance)return; oscillate(A,O,T,P); } }
void flapping(int s,int T){ int A[]={15,15,8,8}; int O[]={-15,15,0,0}; double P[]={0,PI,PI/2,-PI/2}; for(int i=0;i<s;i++){ if(stopDance)return; oscillate(A,O,T,P); } }
void jump(int s,int T){ for(int i=0;i<s;i++){ if(stopDance)return; upDown(1,T); } }
