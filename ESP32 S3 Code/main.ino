#include "wifi.h"
#include "ledscreen.h"
#include "blocks.h"
#include "game.h"
#include "algo.h"

Hand currentHand;

void dealHand(){

  for(int i = 0; i < HAND_SIZE; i++){
    currentHand.piece[i] = shapes[random(SHAPE_COUNT)];
    currentHand.color[i] = strip.Color(random(20, 254), random(20, 254), random(20, 254));
    currentHand.used[i] = false;
  }
}

bool placeBestMove(){ // score moves and place the best fit

  int pieceIndex = 0;
  int x = 0;
  int y = 0;

  if(!pickBestMove(currentHand, &pieceIndex, &x, &y)) return false;

  if(placeShape(currentHand.piece[pieceIndex], x, y, currentHand.color[pieceIndex])){
    currentHand.used[pieceIndex] = true;
    return true;
  }

  return false;
}

void setup(){

  wifiBegin();
  otaUpload();

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
  blocksStart();
  randomSeed(esp_random());

  gameReset();
  dealHand();
}

void loop(){

  otaRecurring();

  if(handEmpty(currentHand)){
    dealHand();
  }

  if(isGameOver(currentHand)){
    delay(1500);
    gameReset();
    dealHand();
    drawBoard();
    return;
  }

  placeBestMove();
  drawBoard();
  delay(500);
}
