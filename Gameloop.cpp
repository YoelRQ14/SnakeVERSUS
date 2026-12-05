#pragma once
#include <Arduino.h>
#include "Matriz.h"
#include "Snake.cpp"
#include "AppleList.cpp"

class Gameloop{

  protected: 

  const unsigned long FIXED_DELTA_TIME = 300;
  unsigned long lastUpdateTime = 0;

  int* gameOver;

  bool alreadyRead1=false;
  bool alreadyRead2=false;

  Snake* Player1;
  Snake* Player2;
  AppleList* Apples;


  
  public:

  Gameloop(int* gameOver){
    lastUpdateTime = millis();
    Player1 = new Snake(A0,A1,2,3);
    Player2 = new Snake(A2,A3,3,12);
    Apples = new AppleList();
    this->gameOver = gameOver;
  }

  ~Gameloop(){
    delete Player1;
    Player1 = nullptr;

    delete Player2;
    Player2 = nullptr;

    delete Apples;
    Apples = nullptr;
  }

  void Init(){
  }

  void Run(){
    
    Input();

    unsigned long currentTime = millis();

    if (currentTime - lastUpdateTime >= FIXED_DELTA_TIME) {

        lastUpdateTime += FIXED_DELTA_TIME;

        alreadyRead1 = false;
        alreadyRead2 = false;
        Update();
        Render();
    }
  }

  void checkGameOver(){
    //Player1 y Player2 colisionan simultaneamente
    if(Player1->isSnakeBody(Player1->getHeadX(), Player1->getHeadY()) && Player2->isSnakeBody(Player2->getHeadX(), Player2->getHeadY()) ||
      Player2->isSnake(Player1->getHeadX(), Player1->getHeadY()) && Player1->isSnake(Player2->getHeadX(), Player2->getHeadY())){
      *gameOver = 3;
      return;
    }

    //Player1 colisiona consigo mismo o con el otro jugador
    if(Player1->isSnakeBody(Player1->getHeadX(), Player1->getHeadY()) ||
      Player2->isSnake(Player1->getHeadX(), Player1->getHeadY()) != nullptr){
      *gameOver = 1;
      Player1->setHeadColor(1);
      delay(500);
      return;
    }

    //Player2 colisiona consigo mismo o con el otro jugador
    if(Player2->isSnakeBody(Player2->getHeadX(), Player2->getHeadY()) ||
      Player1->isSnake(Player2->getHeadX(), Player2->getHeadY()) != nullptr){
      *gameOver = 2;
      Player2->setHeadColor(1);
      delay(500);
      return;
    }

  }

  void Input(){
    
    Player1->inputSnake(&alreadyRead1);
    Player2->inputSnake(&alreadyRead2);
  }

  void Update(){
    checkGameOver();
    if(*gameOver != 0){ return; }

    //Mover serpientes
    Player1->moveSnake();
    Player2->moveSnake();

    //Serpiente come manzana
    if(Apples->checkEatable(Player1->getHeadX(),Player1->getHeadY())){
      Player1->setHeadColor(7);
      Player1->setNewBlock=true;
    }
    if(Apples->checkEatable(Player2->getHeadX(),Player2->getHeadY())){
      Player2->setHeadColor(7);
      Player2->setNewBlock=true;
    }

    //Aparecen manzanas
    Apples->updateApple(Player1, Player2);
  }

  void Render(){
  for (uint8_t y = 0; y < ALTO; y++) {

    // Recorrer las columnas (X)
    for (uint8_t x = 0; x < ANCHO; x++) {

      uint8_t color = 0;
      SnakeBlock* block1 = Player1->isSnake(x, y);
      SnakeBlock* block2 = Player2->isSnake(x, y);
      if(block1 != nullptr){ //pintar led Player1
        color = block1->color;
      } else if(block2 != nullptr){ //pintar led Player2
        color = block2->color;
      } else if ((Apples->isApple(x,y))!=-1){ //pintar led manzana
        color = 1;
      }
      
      encenderLED(x, y, color);
    }

  }

  mostrarMatriz();
  }
};