#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <conio.h>
#include <chrono>
#include <cstring>
#include <cstdlib>
#include "sudoku.h"

using namespace std;

Sudoku::Sudoku() : Game(L"Sudoku")
{
	memset(data, 0, sizeof(data));
	memset(result, 0, sizeof(result));
	memset(answer, 0, sizeof(answer));
	memset(finalanswer, 0, sizeof(finalanswer));
	memset(steppos, 0, sizeof(steppos));
	history.clear();
	difficulty = -1;
	resetdata();
}

bool Sudoku::maingame()
{
	generatefinalanswer();
	ch = MessageBox(NULL, L"是否重新挑战", L"问题", MB_ICONQUESTION | MB_YESNO | MB_SYSTEMMODAL);
	if (ch == IDYES)
	{
		return false;
	}
	else
	{
		return true;
	}
}

void Sudoku::drawboard()
{
	int i;
	event = 0;
	cleardevice();
	setrop2(R2_COPYPEN);
	setlinecolor(BLACK);
	setlinestyle(PS_SOLID);
	RECT firR1 = { r1[0][0],r1[0][1],r1[0][2],r1[0][3] };
	RECT firR2 = { r1[1][0],r1[1][1],r1[1][2],r1[1][3] };
	RECT firR3 = { r1[2][0],r1[2][1],r1[2][2],r1[2][3] };
	RECT TEXT = { text[0],text[1],text[2],text[3] };
	drawtext(L"悔棋", &firR1, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"重开", &firR2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"退出", &firR3, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"当前行棋方", &TEXT, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	rectangle(r1[0][0], r1[0][1], r1[0][2], r1[0][3]);
	rectangle(r1[1][0], r1[1][1], r1[1][2], r1[1][3]);
	rectangle(r1[2][0], r1[2][1], r1[2][2], r1[2][3]);
	rectangle(55, 55, 705, 705);
	setlinestyle(PS_SOLID, 3);
	rectangle(65, 65, 695, 695);
	setlinestyle(PS_SOLID);
	for (i = 65 + 70; i < 695; i += 70)
	{
		if (i == 275 || i == 485)
		{
			setlinestyle(PS_SOLID, 3);
			line(i, 65, i, 695);
			setlinestyle(PS_SOLID);
		}
		else
		{
			line(i, 65, i, 695);
		}
	}
	for (i = 65 + 70; i < 695; i += 70)
	{
		if (i == 275 || i == 485)
		{
			setlinestyle(PS_SOLID, 3);
			line(65, i, 695, i);
			setlinestyle(PS_SOLID);
		}
		else
		{
			line(65, i, 695, i);
		}
	}
	setlinestyle(PS_SOLID, 3);
	return;
}

void Sudoku::restartgame()
{
	if (difficulty != -1)
	{
		ch = MessageBox(NULL, L"是否重新选择难度", L"问题", MB_ICONQUESTION | MB_YESNO | MB_SYSTEMMODAL);
		if (ch == IDYES)
		{
			inputdifficulty();
		}
	}
	else
	{
		inputdifficulty();
	}
	memset(result, 0, sizeof(result));
	memset(data, 0, sizeof(data));
	memset(answer, 0, sizeof(answer));
	memset(finalanswer, 0, sizeof(finalanswer));
	memset(steppos, 0, sizeof(steppos));
	history.clear();
	resetdata();
	return;
}

void Sudoku::generatefinalanswer()
{
	while (true)
	{
		resetdata();
		if (trygeneratefinalanswer() == 1)
		{
			break;
		}
	}
	return;
}

int Sudoku::trygeneratefinalanswer()
{
	for (int number = 0; number < 9; number++)
	{
		for (int gong = 0; gong < 9; )
		{
			vector<int> placeablelist = getplaceableList(number, gong);
			if (placeablelist.size() <= 0)
			{
				resetplaceable(number, gong);
				gong--;
				if (gong < 0)
				{
					number--;
					gong = 8;
				}
				removenum(number, gong);
			}
			else
			{
				dis.param(uniform_int_distribution<>::param_type(0, placeablelist.size() - 1));
				int pos = placeablelist[dis(rd)];
				if (!iscollide(number, gong, pos))
				{
					placeable[number][gong][pos] = false;
				}
				else
				{
					addnum(number, gong, pos);
					gong++;
				}
			}
		}
	}
	resulttoanswer(result);
	return 1;
}

vector<int> Sudoku::getplaceableList(int num, int gong)
{
	vector<int> list;
	for (int pos = 0; pos < 9; pos++)
	{
		if (placeable[num][gong][pos] && result[gong][pos] == 0)
		{
			list.push_back(pos);
		}
	}
	return list;
}

bool Sudoku::iscollide(int number, int gong, int pos)
{
	int row = (gong / 3) * 3 + pos / 3;
	int col = (gong % 3) * 3 + pos % 3;
	int rowinbox = row % 3;
	for (int g = (gong / 3) * 3; g < (gong / 3) * 3 + 3; g++)
	{
		for (int colInBox = 0; colInBox < 3; colInBox++)
		{
			int targetPos = rowinbox * 3 + colInBox;
			if (g != gong && result[g][targetPos] == number + 1)
			{
				return false;
			}
		}
	}
	int colinbox = col % 3;
	for (int g = gong % 3; g < 9; g += 3)
	{
		for (int rowInBox = 0; rowInBox < 3; rowInBox++)
		{
			int targetPos = rowInBox * 3 + colinbox;
			if (g != gong && result[g][targetPos] == number + 1)
			{
				return false;
			}
		}
	}
	return true;
}

void Sudoku::addnum(int number, int gong, int pos)
{
	steppos[number][gong] = pos;
	result[gong][pos] = number + 1;
	notifyallnum(gong, pos, false);
}

void Sudoku::removenum(int number, int gong)
{
	int pos = steppos[number][gong];
	notifyallnum(gong, pos, true);
	result[gong][pos] = 0;
	placeable[number][gong][pos] = false;
	steppos[number][gong] = -1;
}

void Sudoku::notifyallnum(int gong, int pos, bool isAdd)
{
	int row = (gong / 3) * 3 + pos / 3;
	int col = (gong % 3) * 3 + pos % 3;
	int number = (result[gong][pos]) - 1;
	for (int p = 0; p < 9; p++)
	{
		if (p != pos && result[gong][p] == 0)
		{
			placeable[number][gong][p] = isAdd;
		}
	}
	int rowinbox = row % 3;
	for (int g = (gong / 3) * 3; g < (gong / 3) * 3 + 3; g++)
	{
		for (int colInBox = 0; colInBox < 3; colInBox++)
		{
			int targetPos = rowinbox * 3 + colInBox;
			if (result[g][targetPos] == 0)
			{
				placeable[number][g][targetPos] = isAdd;
			}
		}
	}
	int colinbox = col % 3;
	for (int g = gong % 3; g < 9; g += 3)
	{
		for (int rowInBox = 0; rowInBox < 3; rowInBox++)
		{
			int targetPos = rowInBox * 3 + colinbox;
			if (result[g][targetPos] == 0)
			{
				placeable[number][g][targetPos] = isAdd;
			}
		}
	}
}

void Sudoku::resetplaceable(int num, int gong)
{
	for (int pos = 0; pos < 9; pos++)
	{
		if (result[gong][pos] == 0)
		{
			placeable[num][gong][pos] = true;
		}
	}
}

void Sudoku::resetdata()
{
	for (int i = 0; i < 9; ++i)
	{
		for (int j = 0; j < 9; ++j)
		{
			for (int k = 0; k < 9; ++k)
			{
				placeable[i][j][k] = true;
			}
		}
	}
	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			steppos[i][j] = -1;
		}
	}
}

void Sudoku::resulttoanswer(int result[9][9])
{
	for (int gong = 0; gong < 9; gong++)
	{
		for (int pos = 0; pos < 9; pos++)
		{
			int globalRow = (gong / 3) * 3 + (pos / 3);
			int globalCol = (gong % 3) * 3 + (pos % 3);
			answer[globalRow][globalCol] = result[gong][pos];
		}
	}
}

void Sudoku::inputdifficulty()
{
	difficulty = -1;
	InputBox(s, 2, L"请输入你想挑战的难度 (0-3)");
	while (true)
	{
		if (swscanf(s, L"%d", &difficulty) == 1 && difficulty >= 0 && difficulty <= 3)
		{
			break;
		}
		else
		{
			memset(s, 0, sizeof(s));
			InputBox(s, 2, L"输入信息不正确，请重新输入你想挑战的难度 (0-3)");
		}
	}
	return;
}
