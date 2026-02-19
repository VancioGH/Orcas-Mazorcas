#include "definitions.h"
#include <cstdlib>
#include <vector>
#include "Enemy.h"

int convertPos(mPosXY pos)
{

    return pos.mY*SCREENWIDTH+pos.mX;
}

int convertPlayerPos(mPosXY pos)
{
    pos.mX += 2;
    pos.mY += 2;
    return pos.mY * SCREENWIDTH + pos.mX;
}

int convertMapPos(mPosXY pos)
{
    pos.mX += 2;
    pos.mY += 2;
    return convertPos(pos);
}


int randomint(int min, int max)
{
    return rand()%(max-min)+min;
}


