#pragma once
#include <Arduino.h>
#include "blocks.h"
#include "ledscreen.h"

#define HAND_SIZE 3

struct Hand{

  Shape piece[HAND_SIZE];
  uint32_t color[HAND_SIZE];
  bool used[HAND_SIZE];
};

extern uint32_t score;

void gameReset();
bool canPlace(Shape s, int x, int y);
int clearLines();
bool placeShape(Shape s, int x, int y, uint32_t color);
bool canFitAnywhere(Shape s);
bool handEmpty(Hand h);
bool isGameOver(Hand h);
