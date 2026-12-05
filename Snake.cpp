#pragma once
#include <Arduino.h>

class SnakeBlock{
  public: 
    uint8_t PosX;
    uint8_t PosY;
    uint8_t color;
    SnakeBlock* next;


  
  SnakeBlock(uint8_t posX, uint8_t posY, uint8_t color, SnakeBlock* next){
    this->PosX = posX;
    this->PosY = posY;
    this->next = next;
    this->color = color;
  }
};

class Snake{
  public:
    uint8_t length;
    bool setNewBlock;
    uint8_t color;
  
  private:
    SnakeBlock* Head;
    SnakeBlock* Tail;
    uint8_t aPinHoriz;
    uint8_t aPinVert;
    int8_t currentDirectionX;
    int8_t currentDirectionY;

  public: 
  Snake(uint8_t aPinHoriz, uint8_t aPinVert, uint8_t color, uint8_t headPosX){
    //Pines arduino
    this->aPinHoriz = aPinHoriz;
    this->aPinVert = aPinVert;

    //Booleano que indica si hay que añadir un bloque nuevo al final de la serpiente
    setNewBlock = false;

    //Color de la serpiente
    this->color = color;

    //Inicialización 3 primeros bloques
    Tail = new SnakeBlock(headPosX,15,color,nullptr);

    SnakeBlock* middle = new SnakeBlock(headPosX,14,color,Tail);

    Head = new SnakeBlock(headPosX,13,color,middle);

    //Inicialización direcc
    currentDirectionX = 0;
    currentDirectionY = -1;

    length = 3;
  }

  ~Snake(){
    SnakeBlock* aux = Head;
    while (aux != nullptr){
      SnakeBlock* siguiente = aux->next;
      delete aux;
      aux = siguiente;
    }
    Head = nullptr;
    Tail = nullptr;
  }

  SnakeBlock* isSnake(uint8_t x, uint8_t y){
    SnakeBlock* aux = Head;

    while (aux != nullptr){
      if(aux->PosX == x && aux->PosY==y){
        return aux;
      }
      aux = aux->next;
    }

    return nullptr;
  }

  SnakeBlock* isSnakeBody(uint8_t x, uint8_t y){
    SnakeBlock* aux = Head->next;

    while (aux != nullptr){
      if(aux->PosX == x && aux->PosY==y){
        return aux;
      }
      aux = aux->next;
    }

    return nullptr;
  }

  void inputSnake(bool* alreadyRead){
    //Leer dirección joystick
    uint16_t newdX = analogRead(aPinHoriz);
    uint16_t newdY = analogRead(aPinVert);

      //Serial.print(currentDirectionX);
      //Serial.print(" ");
      //Serial.println(currentDirectionY);

    if(currentDirectionX == 0 && !*alreadyRead){ //si dirección actual es vertical
        if(newdX>773){ //cambio a izquierda
          Serial.println(F("Cambio izquierda"));
          currentDirectionX=-1;
          currentDirectionY=0;
          *alreadyRead=true;
        }else if(newdX<250){ //cambio a derecha
          Serial.println(F("Cambio derecha"));
          currentDirectionX=1;
          currentDirectionY=0;
          *alreadyRead=true;
        }
    }else if(currentDirectionY == 0 && !*alreadyRead){ //si dirección actual es horizontal
        if(newdY>773){ //cambio a arriba
          Serial.println(F("Cambio arriba"));
          currentDirectionX=0;
          currentDirectionY=-1;
          *alreadyRead=true;
        }else if(newdY<250){ //cambio a abajo
          Serial.println(F("Cambio abajo"));
          currentDirectionX=0;
          currentDirectionY=1;
          *alreadyRead=true;
        }
      }
    }

  void moveSnake() {
    uint8_t previousX = Head->PosX;
    uint8_t previousY = Head->PosY;
    uint8_t previousCol = Head->color;

    Head->PosX = ((uint8_t) (Head->PosX + currentDirectionX))%16;
    Head->PosY = ((uint8_t) (Head->PosY + currentDirectionY))%16;

    //Actualizar posición y primer movimiento del color
    SnakeBlock* aux = Head->next;
    while (aux != nullptr) {
        uint8_t tempX = aux->PosX;
        uint8_t tempY = aux->PosY;
        uint8_t tempColor = aux->color;

        aux->color = previousCol;
        aux->PosX = previousX;
        aux->PosY = previousY;

        previousX = tempX;
        previousY = tempY;
        previousCol = tempColor;

        aux = aux->next;
    }
    //Segundo movimiento del color
    aux = Head->next;
    while (aux != nullptr) {
        uint8_t tempColor = aux->color;
        aux->color = previousCol;
        previousCol = tempColor;

        aux = aux->next;
    }
    //Añadir bloque
    if(setNewBlock){
      Serial.println(F("Añado bloque"));
      SnakeBlock* newBlock = new SnakeBlock(previousX,previousY,color,nullptr);
      setHeadColor(color);
      Tail->next = newBlock;
      Tail=newBlock;

      setNewBlock=false;
    }
  }

  uint8_t getHeadX(){
      return Head->PosX;
  }

  uint8_t getHeadY(){
      return Head->PosY;
  }

  void setHeadColor(uint8_t color){
      Head->color = color;
  }
};
