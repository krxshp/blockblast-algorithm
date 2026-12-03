#include "wifi.h"
#include "ledscreen.h"
#include "blocks.h"
#include "game.h"

Hand currentHand;

void dealHand(){

  for(int i = 0; i < HAND_SIZE; i++){
    currentHand.piece[i] = shapes[random(SHAPE_COUNT)];
    currentHand.color[i] = strip.Color(random(20, 254), random(20, 254), random(20, 254));
    currentHand.used[i] = false;
  }
}

bool placeFirstFit(){ // temporary stand-in until playing algorithm is added

  for(int i = 0; i < HAND_SIZE; i++){
    if(currentHand.used[i]) continue;

    for(int y = 0; y < HEIGHT; y++){
      for(int x = 0; x < WIDTH; x++){
        if(placeShape(currentHand.piece[i], x, y, currentHand.color[i])){
          currentHand.used[i] = true;
          return true;
        }
      }
    }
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

  placeFirstFit();
  drawBoard();
  delay(500);
}
