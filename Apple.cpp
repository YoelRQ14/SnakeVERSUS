#pragma once
#include <Arduino.h>

class Apple{
  public: 
    uint8_t PosX;
    uint8_t PosY;
    bool exists;

  Apple(uint8_t posX, uint8_t posY, bool exists){
    this->PosX = posX;
    this->PosY = posY;
    this->exists = exists;
  }
};