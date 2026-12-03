#include "game.h"

uint32_t score = 0;

void gameReset(){

  memset(board, 0, sizeof(board));
  memset(boardColor, 0, sizeof(boardColor));
  score = 0;
}

bool canPlace(Shape s, int x, int y){

  if(s.count == 0 || s.count > 9) return false;

  for(int i = 0; i < s.count; i++){
    int bx = x + s.c[i].x;
    int by = y + s.c[i].y;

    if(bx < 0 || bx >= WIDTH || by < 0 || by >= HEIGHT) return false;
    if(board[bx][by]) return false;
  }

  return true;
}

int clearLines(){

  bool fullRow[HEIGHT];
  bool fullCol[WIDTH];
  int cleared = 0;

  for(int y = 0; y < HEIGHT; y++){
    fullRow[y] = true;
    for(int x = 0; x < WIDTH; x++){
      if(!board[x][y]){
        fullRow[y] = false;
        break;
      }
    }
    if(fullRow[y]) cleared++;
  }

  for(int x = 0; x < WIDTH; x++){
    fullCol[x] = true;
    for(int y = 0; y < HEIGHT; y++){
      if(!board[x][y]){
        fullCol[x] = false;
        break;
      }
    }
    if(fullCol[x]) cleared++;
  }

  if(cleared == 0) return 0;

  // clear rows and columns together in one pass
  for(int y = 0; y < HEIGHT; y++){
    for(int x = 0; x < WIDTH; x++){
      if(fullRow[y] || fullCol[x]){
        board[x][y] = false;
        boardColor[x][y] = 0;
      }
    }
  }

  return cleared;
}

bool placeShape(Shape s, int x, int y, uint32_t color){

  if(!canPlace(s, x, y)) return false;

  for(int i = 0; i < s.count; i++){
    int bx = x + s.c[i].x;
    int by = y + s.c[i].y;
    board[bx][by] = true;
    boardColor[bx][by] = color;
  }

  int cleared = clearLines();
  score += s.count;
  if(cleared > 0) score += cleared * 10;

  return true;
}

bool canFitAnywhere(Shape s){

  for(int y = 0; y < HEIGHT; y++){
    for(int x = 0; x < WIDTH; x++){
      if(canPlace(s, x, y)) return true;
    }
  }

  return false;
}

bool handEmpty(Hand h){

  for(int i = 0; i < HAND_SIZE; i++){
    if(!h.used[i]) return false;
  }

  return true;
}

bool isGameOver(Hand h){

  bool hasRemaining = false;

  for(int i = 0; i < HAND_SIZE; i++){
    if(h.used[i]) continue;
    hasRemaining = true;
    if(canFitAnywhere(h.piece[i])) return false;
  }

  return hasRemaining;
}
