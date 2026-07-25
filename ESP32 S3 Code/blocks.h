#pragma once
#include <Arduino.h>

#define SHAPE_COUNT 33

struct Cell{

  int8_t x;
  int8_t y;
};

struct Shape{

  uint8_t count;
  Cell c[9];
};

extern Shape shapes[SHAPE_COUNT];

Shape makeSingle();
Shape makeLine2x1();
Shape makeLine1x2();
Shape makeLine3x1();
Shape makeLine1x3();
Shape makeLine4x1();
Shape makeLine1x4();
Shape makeLine5x1();
Shape makeLine1x5();

Shape makeSquare2x2();
Shape makeRect3x2();
Shape makeRect2x3();
Shape makeSquare3x3();

Shape makeLSmallA();
Shape makeLSmallB();
Shape makeLSmallC();
Shape makeLSmallD();
Shape makeLMediumA();
Shape makeLMediumB();
Shape makeLMediumC();
Shape makeLMediumD();
Shape makeLTallA();
Shape makeLTallB();
Shape makeLTallC();
Shape makeLTallD();
Shape makeLBigA();
Shape makeLBigB();
Shape makeLBigC();
Shape makeLBigD();

Shape makeZigzagA();
Shape makeZigzagB();
Shape makeZigzagC();
Shape makeZigzagD();

void blocksStart();