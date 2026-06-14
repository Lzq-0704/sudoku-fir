#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <conio.h>
#include <chrono>
#include "game.h"

using namespace std;
using namespace chrono;

int r[3][4] = { {130,300,330,380},{400,300,600,380},{670,300,870,380} };
int r1[3][4] = { {760,100,940,180},{760,240,940,320},{760,380,940,460} };
int r2[10][4] = {};
int win_width = 1000, win_height = 760;
int title[] = { 0,20,1000,100 };
int name[] = { 0,660,1000,740 };
int text[] = { 760,690,940,750 };
wchar_t s[30];
int ch = 0;
int i = 0, j = -1;
int event = 0;
MOUSEMSG m;
mt19937 rd(random_device{}());
uniform_int_distribution<int> dis;

int button_judge(int x, int y, int input[3][4])
{
	if (x > input[0][0] && x<input[0][2] && y>input[0][1] && y < input[0][3])return 1;
	if (x > input[1][0] && x<input[1][2] && y>input[1][1] && y < input[1][3])return 2;
	if (x > input[2][0] && x<input[2][2] && y>input[2][1] && y < input[2][3])return 3;
	return 0;
}

int firnotoxy(int input)
{
	return 100 + 40 * input;
}

int firxytono(int input)
{
	return (input / 40) - 2;
}

Game::Game(const wchar_t* name)
{
	wcsncpy_s(gamename, 50, name, _TRUNCATE);
	wcsncpy_s(creator, 50, L"学生", _TRUNCATE);
	wcsncpy_s(copyright, 50, L"©2025 Student", _TRUNCATE);
	version = 1.14514;
	difficulty = 0;
}

void Game::rungame()
{
	while (true)
	{
		restartgame();
		drawboard();
		if (maingame())
		{
			break;
		}
	}
	return;
}

void Game::gameexit()
{
	closegraph();
	exit(0);
}

bool Game::maingame()
{
	return false;
}

void Game::drawboard()
{
}

void Game::restartgame()
{
}
