#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <random>
#include <chrono>
#include <vector>
#include <cstring>
#include <cstdlib>
#include "game.h"
#include "sudoku.h"
#include "fir.h"

using namespace std;

int main()
{
	memset(s, 0, sizeof(s));
	Sudoku sudukugame;
	FIR firgame;
	initgraph(win_width, win_height, NULL);
	for (i = 0; i < 256; i += 5)
	{
		setbkcolor(RGB(i, i, i));
		cleardevice();
		Sleep(15);
	}
	RECT TITLE = { title[0],title[1],title[2],title[3] };
	RECT R1 = { r[0][0],r[0][1],r[0][2],r[0][3] };
	RECT R2 = { r[1][0],r[1][1],r[1][2],r[1][3] };
	RECT R3 = { r[2][0],r[2][1],r[2][2],r[2][3] };
	RECT NAME = { name[0],name[1],name[2],name[3] };
	LOGFONT f;
	gettextstyle(&f);
	_tcscpy(f.lfFaceName, _T("宋体"));
	f.lfHeight = 35;
	f.lfWeight = FW_EXTRABOLD;
	f.lfQuality = ANTIALIASED_QUALITY;
	settextstyle(&f);
	settextcolor(BLACK);
	drawtext(L"小游戏", &TITLE, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"数独", &R1, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"五子棋", &R2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"退出", &R3, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	drawtext(L"设计者：学生", &NAME, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	setlinecolor(BLACK);
	rectangle(r[0][0], r[0][1], r[0][2], r[0][3]);
	rectangle(r[1][0], r[1][1], r[1][2], r[1][3]);
	rectangle(r[2][0], r[2][1], r[2][2], r[2][3]);
	while (true)
	{
		m = GetMouseMsg();
		switch (m.uMsg)
		{
		case WM_MOUSEMOVE:
			setrop2(R2_XORPEN);
			setlinecolor(LIGHTCYAN);
			setlinestyle(PS_SOLID, 3);
			setfillcolor(WHITE);
			if (button_judge(m.x, m.y, r) != 0)
			{
				if (event != button_judge(m.x, m.y, r))
				{
					event = button_judge(m.x, m.y, r);
					fillrectangle(r[event - 1][0], r[event - 1][1], r[event - 1][2], r[event - 1][3]);
				}
			}
			else
			{
				if (event != 0)
				{
					fillrectangle(r[event - 1][0], r[event - 1][1], r[event - 1][2], r[event - 1][3]);
					event = 0;
				}
			}
			break;
		case WM_LBUTTONDOWN:
			switch (button_judge(m.x, m.y, r))
			{
			case 1:
				FlushMouseMsgBuffer();
				sudukugame.rungame();
				sudukugame.gameexit();
				exit(0);
			case 2:
				FlushMouseMsgBuffer();
				firgame.rungame();
				firgame.gameexit();
				exit(0);
			case 3:
				closegraph();
				exit(0);
			default:
				FlushMouseMsgBuffer();
				break;
			}
			break;
		}
	}
	return 0;
}
