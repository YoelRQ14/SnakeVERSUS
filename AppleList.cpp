#pragma once
#include <Arduino.h>
#include "Apple.cpp"
#include "Snake.cpp"

class AppleList{
  public: 
    uint8_t maxApples = 5;
    Apple* array[5];

  AppleList(){
    for(int i = 0; i < maxApples; i++){
      array[i] = new Apple(0,0, false);
    }
  }

  ~AppleList(){
    for(int i = 0; i < maxApples; i++){
      delete array[i];
      array[i] = nullptr;
    }
  }

  int8_t getFreeApple() {
    for (uint8_t i = 0; i < maxApples; i++) {
      if (!array[i]->exists) {
        return i;
      }
    }

    return -1;
  }

  int8_t isApple(uint8_t x, uint8_t y){
    for(int i = 0; i < maxApples; i++){
      if(array[i]-> exists && array[i]->PosX == x && array[i]->PosY == y){
        return i;
      }
    }
    return -1;
  }

  void updateApple(Snake* player1, Snake* player2){
    spawnApple(player1, player2);
  }

  void spawnApple(Snake* player1, Snake* player2){
    int8_t idx = getFreeApple();

    if (idx != -1){
      uint8_t x, y;

      do {
        x = random(0, 16);
        y = random(0, 16);
      } while(isApple(x,y)!=-1
      || (player1 != nullptr && player1->isSnake(x, y) != nullptr)
      || (player2 != nullptr && player2->isSnake(x, y) != nullptr));

      array[idx]->PosX = x;
      array[idx]->PosY = y;
      array[idx]->exists = true;
    }
  }

  bool checkEatable(uint8_t playerNextX, uint8_t playerNextY){
    int i=isApple(playerNextX, playerNextY);
    if(i!=-1){
      array[i]->exists = false;
      Serial.println(F("Manzana comida"));
    }
    return i!=-1;
  }

};