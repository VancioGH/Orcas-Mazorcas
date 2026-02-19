#pragma once


#define MAPWIDTH 45
#define MAPHEIGHT 45
#define MAPWIDTHM 2
#define MAPHEIGHTM 2
#define MAPSIZE MAPWIDTH*MAPHEIGHT

#define SCREENWIDTH 96
#define SCREENHEIGHT 54
#define SCREENSIZE SCREENWIDTH * SCREENHEIGHT

#define TEXTWIDTH 5
#define TEXTHEIGHT 5
#define TEXTSIZE TEXTWIDTH * TEXTHEIGHT

enum entityType {
	WALL,EMPTY
};

enum Keys {
	KEYRIGHT=39,
	KEYDOWN=40,
	KEYLEFT=37,
	KEYUP=38,
	SPACE=32
};

enum obj {
	NONE=0, TREASURE=1, WEAPON=2
};

struct mPosXY
{
	int mX;
	int mY;
};

int convertPos(mPosXY pos);
int convertMapPos(mPosXY pos);
int convertPlayerPos(mPosXY pos);



int randomint(int min, int max);

enum Direction {
	NORTH=1,
	SOUTH=2,
	EAST=4,
	WEST=8
};

