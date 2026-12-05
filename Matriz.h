#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define PIN_LED 4
#define ANCHO 16
#define ALTO 16
#define NUM_LEDS 256
#define BRILLO 150


  // 3 bits por LED = 96 bytes
  inline uint8_t matriz[96] = {0};
  inline Adafruit_NeoPixel tira(NUM_LEDS, PIN_LED, NEO_GRB + NEO_KHZ800);

  // Guarda el color usando 3 bits por LED.
  inline void guardarColor(uint16_t led, uint8_t color) {
    
    if (led >= NUM_LEDS) return;

    color &= 0b111;

    uint16_t bitInicial = led * 3;

    for (uint8_t i = 0; i < 3; i++) {
      uint16_t bit = bitInicial + i;
      uint16_t bytePos = bit / 8;
      uint8_t bitPos = bit % 8;
      uint8_t mascara = (1 << bitPos);

      if (color & (1 << i)) {
        matriz[bytePos] |= mascara;
      } else {
        matriz[bytePos] &= ~mascara;
      }
    }
  }


  // Devuelve el color almacenado de un LED.
  inline uint8_t obtenerColor(uint16_t led) {
    if (led >= NUM_LEDS) return 0;

    uint8_t color = 0;
    uint16_t bitInicial = led * 3;

    for (uint8_t i = 0; i < 3; i++) {
      uint16_t bit = bitInicial + i;
      uint16_t bytePos = bit / 8;
      uint8_t bitPos = bit % 8;

      if (matriz[bytePos] & (1 << bitPos)) {
        color |= (1 << i);
      }
    }

    return color;
  }


  // Convierte el codigo de color a RGB.
  // 0 = Apagado
  // 1 = Rojo
  // 2 = Verde
  // 3 = Azul
  // 4 = Amarillo
  // 5 = Cian
  // 6 = Magenta
  // 7 = Blanco
  inline uint32_t convertirColor(uint8_t color) {
    switch (color) {
      case 1: return tira.Color(BRILLO, 0, 0);
      case 2: return tira.Color(0, BRILLO, 0);
      case 3: return tira.Color(0, 0, BRILLO);
      case 4: return tira.Color(BRILLO, BRILLO, 0);
      case 5: return tira.Color(0, BRILLO, BRILLO);
      case 6: return tira.Color(BRILLO, 0, BRILLO);
      case 7: return tira.Color(BRILLO, BRILLO, BRILLO);
      default: return 0;
    }
  }


  // Enciende un LED pasando X, Y y COLOR.
  // Actualiza solo ese LED en el buffer de la libreria
  // y envia los datos a la tira.
  inline void encenderLED(uint8_t x, uint8_t y, uint8_t color) {
  if (x >= ANCHO || y >= ALTO) return;

  uint16_t led;

  if (y % 2 == 0) {
    // Filas pares: derecha a izquierda
    led = y * ANCHO + x;
  } else {
    // Filas impares: izquierda a derecha
    led = y * ANCHO + (ANCHO - 1 - x);
  }

  guardarColor(led, color);
  tira.setPixelColor(led, convertirColor(color));
}

  // Apaga toda la matriz.
  inline void apagarMatriz() {
    for (uint16_t i = 0; i < sizeof(matriz); i++) {
      matriz[i] = 0;
    }

    tira.clear();
    tira.show();
  }

  inline void mostrarMatriz() {
    tira.show();
  }