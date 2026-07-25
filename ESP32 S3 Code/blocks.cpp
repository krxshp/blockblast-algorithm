#include "blocks.h"

Shape shapes[SHAPE_COUNT];

Shape makeSingle(){

  return{1, {{0, 0}}};
}

Shape makeLine2x1(){

  return{2, {{0, 0}, {1, 0}}};
}

Shape makeSquare2x2(){

  return{4, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}};
}

Shape makeLine1x2(){

  return{2, {{0, 0}, {0, 1}}};
}

Shape makeLine3x1(){

  return{3, {{0, 0}, {1, 0}, {2, 0}}};
}

Shape makeLine1x3(){

  return{3, {{0, 0}, {0, 1}, {0, 2}}};
}

Shape makeLine4x1(){

  return{4, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}};
}

Shape makeLine1x4(){

  return{4, {{0, 0}, {0, 1}, {0, 2}, {0, 3}}};
}

Shape makeLine5x1(){

  return{5, {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}}};
}

Shape makeLine1x5(){

  return{5, {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}}};
}

Shape makeRect3x2(){

  return{6, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}, {2, 1}}};
}

Shape makeRect2x3(){

  return{6, {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {0, 2}, {1, 2}}};
}

Shape makeSquare3x3(){

  return{9, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}, {2, 1}, {0, 2}, {1, 2}, {2, 2}}};
}

Shape makeLSmallA(){

  return{3, {{0, 0}, {1, 0}, {0, 1}}};
}

Shape makeLSmallB(){

  return{3, {{0, 0}, {1, 0}, {1, 1}}};
}

Shape makeLSmallC(){

  return{3, {{0, 0}, {0, 1}, {1, 1}}};
}

Shape makeLSmallD(){

  return{3, {{1, 0}, {0, 1}, {1, 1}}};
}

Shape makeLMediumA(){

  return{4, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}};
}

Shape makeLMediumB(){

  return{4, {{0, 0}, {1, 0}, {2, 0}, {2, 1}}};
}

Shape makeLMediumC(){

  return{4, {{0, 0}, {0, 1}, {1, 1}, {2, 1}}};
}

Shape makeLMediumD(){

  return{4, {{2, 0}, {0, 1}, {1, 1}, {2, 1}}};
}

Shape makeLTallA(){

  return{4, {{0, 0}, {0, 1}, {0, 2}, {1, 0}}};
}

Shape makeLTallB(){

  return{4, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}};
}

Shape makeLTallC(){

  return{4, {{0, 2}, {1, 0}, {1, 1}, {1, 2}}};
}

Shape makeLTallD(){

  return{4, {{0, 0}, {0, 1}, {0, 2}, {1, 2}}};
}

Shape makeLBigA(){

  return{5, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {0, 2}}};
}

Shape makeLBigB(){

  return{5, {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}}};
}

Shape makeLBigC(){

  return{5, {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}}};
}

Shape makeLBigD(){

  return{5, {{2, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}}};
}
Shape makeZigzagA(){

  return{4, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}};
}

Shape makeZigzagB(){

  return{4, {{1, 0}, {2, 0}, {0, 1}, {1, 1}}};
}

Shape makeZigzagC(){

  return{4, {{0, 0}, {0, 1}, {1, 1}, {1, 2}}};
}

Shape makeZigzagD(){

  return{4, {{1, 0}, {0, 1}, {1, 1}, {0, 2}}};
}



void blocksStart(){

  shapes[0] = makeSingle();
  shapes[1] = makeLine2x1();
  shapes[2] = makeLine1x2();
  shapes[3] = makeLine3x1();
  shapes[4] = makeLine1x3();
  shapes[5] = makeLine4x1();
  shapes[6] = makeLine1x4();
  shapes[7] = makeLine5x1();
  shapes[8] = makeLine1x5();
  shapes[9] = makeSquare2x2();
  shapes[10] = makeRect3x2();
  shapes[11] = makeRect2x3();
  shapes[12] = makeSquare3x3();
  shapes[13] = makeLSmallA();
  shapes[14] = makeLSmallB();
  shapes[15] = makeLSmallC();
  shapes[16] = makeLSmallD();
  shapes[17] = makeLMediumA();
  shapes[18] = makeLMediumB();
  shapes[19] = makeLMediumC();
  shapes[20] = makeLMediumD();
  shapes[21] = makeLTallA();
  shapes[22] = makeLTallB();
  shapes[23] = makeLTallC();
  shapes[24] = makeLTallD();
  shapes[25] = makeLBigA();
  shapes[26] = makeLBigB();
  shapes[27] = makeLBigC();
  shapes[28] = makeLBigD();
  shapes[29] = makeZigzagA();
  shapes[30] = makeZigzagB();
  shapes[31] = makeZigzagC();
  shapes[32] = makeZigzagD();
}