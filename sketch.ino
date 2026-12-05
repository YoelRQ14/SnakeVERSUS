#pragma once
#include <Arduino.h>
#include "Matriz.h"
#include "Gameloop.cpp"
#include "Display.h"

Gameloop* game = nullptr;
bool gameStarted = false;
int gameOver = 0;

void emptySerial(){
  while (Serial.available() > 0) {
    Serial.read();
  }
}

void GameInit(){
  tira.begin();
  game = new Gameloop(&gameOver);
  game->Init();
}

void setup() {
  Serial.begin(9600);
  displayInit();
  pinMode(5, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);
  Serial.println(F("Matriz WS2812B iniciada"));
  Serial.println(F("Pulsa ENTER para iniciar una nueva partida"));
  oled.println(F("Pulsa cualquiera de "));
  oled.println(F("los Joysticks para"));
  oled.println(F("iniciar partida"));
}

void loop() {
  if (!gameStarted) {
        if ((digitalRead(5) == LOW) || (digitalRead(6) == LOW)) {
          oled.clear();
          gameStarted = true;
          GameInit();
        }
      return;
    }

  game->Run();

  if(gameOver != 0){
    
    if(gameOver == 1){
      oled.println(F("Ha ganado el"));
      oled.println(F("jugador AZUL"));
    } else if (gameOver == 2){
      oled.println(F("Ha ganado el"));
      oled.println(F("jugador VERDE"));
    } else {
      oled.println(F("Ha habido un"));
      oled.println(F("EMPATE"));
    }

    delete game;
    game = nullptr;
    apagarMatriz();
    gameOver = 0;
    gameStarted = false;

    delay(2000);

    emptySerial();
    oled.clear();
    oled.println(F("Pulsa cualquiera de "));
    oled.println(F("los Joysticks para"));
    oled.println(F("iniciar partida"));
  }
}