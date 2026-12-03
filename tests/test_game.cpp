#include <stdio.h>
#include <stdlib.h>
#include "blocks.h"
#include "ledscreen.h"
#include "game.h"

int testsRun = 0;
int testsFailed = 0;

void check(bool cond, const char* msg){

  testsRun++;
  if(!cond){
    testsFailed++;
    printf("FAIL: %s\n", msg);
  }
}

void testValidPlace(){

  gameReset();
  Shape sq = makeSquare2x2();
  uint32_t col = 0x112233;

  check(canPlace(sq, 1, 2), "2x2 can place at (1, 2)");
  check(placeShape(sq, 1, 2, col), "2x2 placeShape returns true");

  check(board[1][2] && boardColor[1][2] == col, "cell (1, 2) filled with color");
  check(board[2][2] && boardColor[2][2] == col, "cell (2, 2) filled with color");
  check(board[1][3] && boardColor[1][3] == col, "cell (1, 3) filled with color");
  check(board[2][3] && boardColor[2][3] == col, "cell (2, 3) filled with color");
  check(!board[0][2] && !board[3][2], "adjacent cells stay empty");
  check(score == 4, "score increases by placed cell count");
}

void testBlockedAndOutOfBounds(){

  gameReset();
  Shape line3 = makeLine3x1();
  Shape sq3 = makeSquare3x3();

  check(!canPlace(line3, -1, 0), "negative x rejected");
  check(!canPlace(line3, 0, -1), "negative y rejected");
  check(!canPlace(line3, 6, 0), "3x1 at x=6 goes out of bounds");
  check(canPlace(line3, 5, 0), "3x1 at x=5 fits right edge");
  check(!canPlace(sq3, 6, 6), "3x3 at (6, 6) goes out of bounds");
  check(canPlace(sq3, 5, 5), "3x3 at (5, 5) fits bottom-right corner");

  check(placeShape(line3, 2, 2, 0xAA0000), "initial 3x1 placement succeeds");
  check(!canPlace(makeSingle(), 3, 2), "overlapping single cell rejected");
  check(!placeShape(makeSquare2x2(), 1, 1, 0x00BB00), "overlapping 2x2 rejected");
  check(boardColor[2][2] == 0xAA0000, "existing color untouched after failed place");
  check(!board[1][1], "no partial write on failed place");
}

void testRowClear(){

  gameReset();

  for(int x = 0; x < WIDTH - 1; x++){
    board[x][3] = true;
    boardColor[x][3] = 0x123456;
  }

  // marker outside row 3
  board[0][2] = true;
  boardColor[0][2] = 0xABCDEF;

  check(placeShape(makeSingle(), 7, 3, 0xFF0000), "completing row 3 succeeds");

  bool rowCleared = true;
  for(int x = 0; x < WIDTH; x++){
    if(board[x][3] || boardColor[x][3] != 0) rowCleared = false;
  }

  check(rowCleared, "row 3 cleared completely");
  check(board[0][2] && boardColor[0][2] == 0xABCDEF, "cell outside row 3 kept");
  check(score == 11, "score counts 1 cell + 10 for 1 line");
}

void testColClear(){

  gameReset();

  for(int y = 0; y < HEIGHT - 1; y++){
    board[4][y] = true;
    boardColor[4][y] = 0x224466;
  }

  // marker outside col 4
  board[3][0] = true;
  boardColor[3][0] = 0x654321;

  check(placeShape(makeSingle(), 4, 7, 0x00FF00), "completing col 4 succeeds");

  bool colCleared = true;
  for(int y = 0; y < HEIGHT; y++){
    if(board[4][y] || boardColor[4][y] != 0) colCleared = false;
  }

  check(colCleared, "col 4 cleared completely");
  check(board[3][0] && boardColor[3][0] == 0x654321, "cell outside col 4 kept");
  check(score == 11, "score counts 1 cell + 10 for 1 line");
}

void testSimultaneousRowAndColClear(){

  gameReset();

  for(int x = 0; x < WIDTH; x++){
    if(x == 5) continue;
    board[x][2] = true;
    boardColor[x][2] = 0x111111;
  }

  for(int y = 0; y < HEIGHT; y++){
    if(y == 2) continue;
    board[5][y] = true;
    boardColor[5][y] = 0x222222;
  }

  board[0][0] = true;
  boardColor[0][0] = 0x999999;

  check(placeShape(makeSingle(), 5, 2, 0xFFFFFF), "placing intersection completes row and col");

  bool bothCleared = true;
  for(int x = 0; x < WIDTH; x++){
    if(board[x][2] || boardColor[x][2] != 0) bothCleared = false;
  }
  for(int y = 0; y < HEIGHT; y++){
    if(board[5][y] || boardColor[5][y] != 0) bothCleared = false;
  }

  check(bothCleared, "row 2 and col 5 both cleared in one pass");
  check(board[0][0] && boardColor[0][0] == 0x999999, "unrelated cell untouched");
  check(score == 21, "score counts 1 cell + 20 for 2 lines");
}

void testFailDetection(){

  gameReset();

  bool allFitEmpty = true;
  for(int i = 0; i < SHAPE_COUNT; i++){
    if(!canFitAnywhere(shapes[i])) allFitEmpty = false;
  }
  check(allFitEmpty, "all 33 shapes fit on an empty board");

  // checkerboard leaves only isolated 1x1 gaps
  for(int y = 0; y < HEIGHT; y++){
    for(int x = 0; x < WIDTH; x++){
      if((x + y) % 2 == 0) board[x][y] = true;
    }
  }

  check(canFitAnywhere(makeSingle()), "1x1 fits on checkerboard");
  check(!canFitAnywhere(makeLine2x1()), "2x1 cannot fit on checkerboard");
  check(!canFitAnywhere(makeSquare2x2()), "2x2 cannot fit on checkerboard");

  Hand h;
  h.piece[0] = makeSquare2x2();
  h.piece[1] = makeLine2x1();
  h.piece[2] = makeSingle();
  h.color[0] = 0xFF0000;
  h.color[1] = 0x00FF00;
  h.color[2] = 0x0000FF;
  h.used[0] = false;
  h.used[1] = false;
  h.used[2] = false;

  check(!isGameOver(h), "not game over when 1 of 3 pieces fits");

  h.used[2] = true;
  check(isGameOver(h), "game over when none of remaining pieces fit");

  h.used[0] = true;
  h.used[1] = true;
  check(handEmpty(h), "handEmpty true when all 3 pieces used");
  check(!isGameOver(h), "empty hand is not game over");

  // completely full board
  for(int y = 0; y < HEIGHT; y++){
    for(int x = 0; x < WIDTH; x++){
      board[x][y] = true;
    }
  }
  check(!canFitAnywhere(makeSingle()), "1x1 cannot fit on full board");
}

int main(){

  blocksStart();

  testValidPlace();
  testBlockedAndOutOfBounds();
  testRowClear();
  testColClear();
  testSimultaneousRowAndColClear();
  testFailDetection();

  printf("Ran %d checks, %d failed.\n", testsRun, testsFailed);
  return testsFailed == 0 ? 0 : 1;
}
