#pragma once

#include <graphics.h>
#include <windows.h>
#include <random>

extern int r[3][4];
extern int r1[3][4];
extern int r2[10][4];
extern int win_width, win_height;
extern int title[];
extern int name[];
extern int text[];
extern wchar_t s[30];
extern int ch;
extern int i, j;
extern int event;
extern MOUSEMSG m;
extern std::mt19937 rd;
extern std::uniform_int_distribution<int> dis;

int button_judge(int x, int y, int input[3][4]);
int firnotoxy(int input);
int firxytono(int input);

class Game
{
public:
	wchar_t gamename[50];
	wchar_t creator[50];
	wchar_t copyright[50];
	int difficulty;
	double version;

	Game(const wchar_t* name);
	void rungame();
	void gameexit();

private:
	virtual bool maingame();
	virtual void drawboard();
	virtual void restartgame();
};
