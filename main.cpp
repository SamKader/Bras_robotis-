#include <Arduino.h>
#include <Servo.h>

// ----- Pins des servos -----
const int pinServoBase   = 3;
const int pinServoEpaule = 5;
const int pinServoCoude  = 6;
const int pinServoPince  = 9;

// ----- Servos -----
Servo servoBase;
Servo servoEpaule;
Servo servoCoude;
Servo servoPince;

// ----- Positions actuelles -----
int posBase   = 90;
int posEpaule = 100;
int posCoude  = 140;
int posPince  = 30;   // pince fermée par défaut

// ----- FONCTIONS -----

// mouvement progressif pour 1 servo
void tournber_servomoteur(Servo &servo, int &positionActuelle, int positionFinale, int pas = 1, int delaiMs = 20) {
  positionFinale = constrain(positionFinale, 0, 180);
  if (positionFinale > positionActuelle) {
    for (int pos = positionActuelle; pos <= positionFinale; pos += pas) {
      servo.write(pos);
      delay(delaiMs);
    }
  } else {
    for (int pos = positionActuelle; pos >= positionFinale; pos -= pas) {
      servo.write(pos);
      delay(delaiMs);
    }
  }
  positionActuelle = positionFinale;
}

// bouger épaule + coude ensemble
void bougerBras(int angleEpauleFinal, int angleCoudeFinal, int pas = 1, int delaiMs = 20) {
  angleEpauleFinal = constrain(angleEpauleFinal, 0, 180);
  angleCoudeFinal  = constrain(angleCoudeFinal,  0, 180);

  while (posEpaule != angleEpauleFinal || posCoude != angleCoudeFinal) {
    if (posEpaule < angleEpauleFinal) posEpaule += pas;
    else if (posEpaule > angleEpauleFinal) posEpaule -= pas;
    servoEpaule.write(posEpaule);

    if (posCoude < angleCoudeFinal) posCoude += pas;
    else if (posCoude > angleCoudeFinal) posCoude -= pas;
    servoCoude.write(posCoude);

    delay(delaiMs);
  }
}

// fonctions spécifiques
void tournerBase(int angle) { tournber_servomoteur(servoBase, posBase, angle); }
void ouvrirPince()          { tournber_servomoteur(servoPince, posPince, 180); }
void fermerPince(int angle) { tournber_servomoteur(servoPince, posPince, angle); }

void resetBras() {
  tournerBase(90);
  bougerBras(100, 140); // position repos
  fermerPince(30);
}

void bougerEpaule(int angle) { 
  tournber_servomoteur(servoEpaule, posEpaule, angle); } 

void bougerCoude(int angle) {
     tournber_servomoteur(servoCoude, posCoude, angle); }

// ----- SETUP -----
void setup() {
  Serial.begin(115200);

  servoBase.attach(pinServoBase,1000,2000);
  servoEpaule.attach(pinServoEpaule);
  servoCoude.attach(pinServoCoude,1000,2000);
  servoPince.attach(pinServoPince,1000,2000);

  // pas de mouvement brusque : mettre directement les servos à leur pos initiale
  servoBase.write(posBase);
  servoEpaule.write(posEpaule);
  servoCoude.write(posCoude);
  servoPince.write(posPince);

  delay(1000);
}

void prendre(int pos){

  tournerBase(pos);
  delay(1000);

  bougerCoude(20); // monter la coude
  delay(500);

  ouvrirPince(); // ouvrir la pince

  bougerEpaule(160); // descendre l'epaule
  delay(500);

  fermerPince(0);

  bougerBras(80,100);

}

void remonter(){

}
void deposer(int pos){
  tournerBase(pos);
  delay(1000);

  bougerCoude(20); // monter la coude
  delay(500);

  bougerEpaule(160);

  ouvrirPince(); // ouvrir la pince

  bougerBras(80,100);
  delay(500);
  fermerPince(0);

}

// ----- LOOP : séquence de manipulation -----
void loop() {
  Serial.println("Séquence : Prendre un objet et le déplacer");

  //================= essayer===============
  prendre(30);
  deposer(160);

  //=============== fin essaie ===================

  //  prendre un objet  en bas
  //tournerBase(120);          // pivoter vers l'objet
  //bougerBras(100, 80);       // descendre bras

  // 2) Ouvrir la pince
  //ouvrirPince();
 // delay(500);

  // 3) Descendre un peu plus pour attraper
  //bougerBras(80, 100);
  //delay(500);

  // 

  //resetBras();
 // delay(3000);
}
