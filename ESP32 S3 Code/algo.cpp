#include "algo.h"

#define SCORE_CLEAR 60
#define SCORE_MULTI_CLEAR 40
#define SCORE_OCCUPIED -2
#define SCORE_HOLE -25
#define SCORE_ALMOST_FULL -12
#define SCORE_TRANSITION -2
#define SCORE_STRANDED -2000
#define SCORE_MIN -1000000

static bool canPlaceOnGrid(const bool grid[WIDTH][HEIGHT], Shape s, int x, int y){

  if(s.count == 0 || s.count > 9) return false;

  for(int i = 0; i < s.count; i++){
    int bx = x + s.c[i].x;
    int by = y + s.c[i].y;

    if(bx < 0 || bx >= WIDTH || by < 0 || by >= HEIGHT) return false;
    if(grid[bx][by]) return false;
  }

  return true;
}

static bool canFitOnGrid(const bool grid[WIDTH][HEIGHT], Shape s){

  for(int y = 0; y < HEIGHT; y++){
    for(int x = 0; x < WIDTH; x++){
      if(canPlaceOnGrid(grid, s, x, y)) return true;
    }
  }

  return false;
}

static int applyMove(bool grid[WIDTH][HEIGHT], Shape s, int x, int y){

  for(int i = 0; i < s.count; i++){
    grid[x + s.c[i].x][y + s.c[i].y] = true;
  }

  bool fullRow[HEIGHT];
  bool fullCol[WIDTH];
  int cleared = 0;

  for(int row = 0; row < HEIGHT; row++){
    fullRow[row] = true;
    for(int col = 0; col < WIDTH; col++){
      if(!grid[col][row]){
        fullRow[row] = false;
        break;
      }
    }
    if(fullRow[row]) cleared++;
  }

  for(int col = 0; col < WIDTH; col++){
    fullCol[col] = true;
    for(int row = 0; row < HEIGHT; row++){
      if(!grid[col][row]){
        fullCol[col] = false;
        break;
      }
    }
    if(fullCol[col]) cleared++;
  }

  if(cleared == 0) return 0;

  for(int row = 0; row < HEIGHT; row++){
    for(int col = 0; col < WIDTH; col++){
      if(fullRow[row] || fullCol[col]){
        grid[col][row] = false;
      }
    }
  }

  return cleared;
}

static int scoreBoard(const bool grid[WIDTH][HEIGHT], int cleared){

  int occupied = 0;
  int holes = 0;
  int almostFull = 0;
  int transitions = 0;

  for(int y = 0; y < HEIGHT; y++){
    int rowFilled = 0;
    int emptyRuns = 0;
    bool inEmpty = false;

    for(int x = 0; x < WIDTH; x++){
      if(grid[x][y]){
        occupied++;
        rowFilled++;
        inEmpty = false;
      }else{
        if(!inEmpty){
          emptyRuns++;
          inEmpty = true;
        }

        // empty cell walled off on all four sides
        bool blockedLeft = (x == 0) || grid[x - 1][y];
        bool blockedRight = (x == WIDTH - 1) || grid[x + 1][y];
        bool blockedUp = (y == 0) || grid[x][y - 1];
        bool blockedDown = (y == HEIGHT - 1) || grid[x][y + 1];
        if(blockedLeft && blockedRight && blockedUp && blockedDown){
          holes++;
        }
      }

      if(x + 1 < WIDTH && grid[x][y] != grid[x + 1][y]) transitions++;
      if(y + 1 < HEIGHT && grid[x][y] != grid[x][y + 1]) transitions++;
    }

    if(rowFilled == WIDTH - 1 || (rowFilled == WIDTH - 2 && emptyRuns > 1)){
      almostFull++;
    }
  }

  for(int x = 0; x < WIDTH; x++){
    int colFilled = 0;
    int emptyRuns = 0;
    bool inEmpty = false;

    for(int y = 0; y < HEIGHT; y++){
      if(grid[x][y]){
        colFilled++;
        inEmpty = false;
      }else{
        if(!inEmpty){
          emptyRuns++;
          inEmpty = true;
        }
      }
    }

    if(colFilled == HEIGHT - 1 || (colFilled == HEIGHT - 2 && emptyRuns > 1)){
      almostFull++;
    }
  }

  int total = 0;
  if(cleared > 0){
    total += cleared * SCORE_CLEAR;
    if(cleared > 1) total += (cleared - 1) * SCORE_MULTI_CLEAR;
  }

  total += occupied * SCORE_OCCUPIED;
  total += holes * SCORE_HOLE;
  total += almostFull * SCORE_ALMOST_FULL;
  total += transitions * SCORE_TRANSITION;

  return total;
}

static int scoreFollowUp(const bool grid1[WIDTH][HEIGHT], Hand h, int firstPiece){

  int remaining = 0;
  for(int i = 0; i < HAND_SIZE; i++){
    if(i != firstPiece && !h.used[i]) remaining++;
  }

  if(remaining == 0) return 0;

  // 1-ply lookahead over the next remaining piece
  bool hasFollowUp = false;
  int bestFollowUp = SCORE_MIN;
  bool grid2[WIDTH][HEIGHT];

  for(int j = 0; j < HAND_SIZE; j++){
    if(j == firstPiece || h.used[j]) continue;

    for(int y2 = 0; y2 < HEIGHT; y2++){
      for(int x2 = 0; x2 < WIDTH; x2++){
        if(!canPlaceOnGrid(grid1, h.piece[j], x2, y2)) continue;

        memcpy(grid2, grid1, sizeof(grid2));
        int cleared2 = applyMove(grid2, h.piece[j], x2, y2);
        int moveScore = scoreBoard(grid2, cleared2);

        if(remaining > 1){
          for(int k = 0; k < HAND_SIZE; k++){
            if(k == firstPiece || k == j || h.used[k]) continue;
            if(!canFitOnGrid(grid2, h.piece[k])){
              moveScore += SCORE_STRANDED;
            }
          }
        }

        if(!hasFollowUp || moveScore > bestFollowUp){
          hasFollowUp = true;
          bestFollowUp = moveScore;
        }
      }
    }
  }

  if(!hasFollowUp) return SCORE_STRANDED * remaining;
  return bestFollowUp;
}

bool pickBestMove(Hand h, int* pieceIndex, int* x, int* y){

  bool found = false;
  int bestScore = SCORE_MIN;
  int bestPiece = -1;
  int bestX = 0;
  int bestY = 0;
  bool grid1[WIDTH][HEIGHT];

  for(int i = 0; i < HAND_SIZE; i++){
    if(h.used[i]) continue;

    for(int py = 0; py < HEIGHT; py++){
      for(int px = 0; px < WIDTH; px++){
        if(!canPlaceOnGrid(board, h.piece[i], px, py)) continue;

        memcpy(grid1, board, sizeof(grid1));
        int cleared = applyMove(grid1, h.piece[i], px, py);
        int totalScore = scoreBoard(grid1, cleared) + scoreFollowUp(grid1, h, i);

        if(!found || totalScore > bestScore){
          found = true;
          bestScore = totalScore;
          bestPiece = i;
          bestX = px;
          bestY = py;
        }
      }
    }
  }

  if(!found) return false;

  if(pieceIndex) *pieceIndex = bestPiece;
  if(x) *x = bestX;
  if(y) *y = bestY;
  return true;
}
