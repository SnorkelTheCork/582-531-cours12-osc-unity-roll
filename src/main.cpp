#include <Arduino.h>
#include <M5_PbHub.h>
#include <M5_Encoder.h>
#include <FastLED.h>
#include <MicroOscSlip.h>
#define BROCHE_ATOM_PIXEL 27

MicroOscSlip<128> monOsc(&Serial);
CRGB atomPixel;
M5_PbHub myPbHub;
M5_Encoder myEncoder;
unsigned long monChronoDepart;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  myEncoder.begin();
  myPbHub.begin();
  FastLED.addLeds<WS2812, BROCHE_ATOM_PIXEL , GRB>(&atomPixel, 1); 

  atomPixel = CRGB(255,0,0);
  FastLED.show();
  delay(1000);
  atomPixel = CRGB(0,255,0);
  FastLED.show();
  delay(1000);
  atomPixel = CRGB(0,0,255);
  FastLED.show();
  delay(1000);
  atomPixel = CRGB(255,255,255);
  FastLED.show();
}

void loop() {
  // Mise à jour des valeurs de l'encodeur. 
  // Doit être appelé régulièrement.
  // Doit être appelé avant de lire les valeurs.
  myEncoder.update();
  // Lecture de la rotation de l'encodeur
  int valeurEncodeur = myEncoder.getEncoderRotation();
  // Lecture du changement depuis la dernière lecture
  int changementEncodeur = myEncoder.getEncoderChange();
  // Lecture du bouton 
  int etatBouton = myEncoder.getButtonState();

  monOsc.sendInt("/rotation", valeurEncodeur);
  monOsc.sendInt("/bouton", etatBouton);

  /*if ( millis() - monChronoDepart >= 20 ) { 
    monChronoDepart = millis();
  }

  if (changementEncodeur < 0)
  {
    myEncoder.setLEDColorLeft( 255, 0, 67 );
  } else if (changementEncodeur > 0) {
    myEncoder.setLEDColorRight( 0, 200, 255 );
  } else {
    myEncoder.setLEDColorBoth(0, 0, 0 );
  }*/

  delay(20);
}