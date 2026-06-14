#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <conio.h>
#include <chrono>
#include <cstring>
#include <cstdlib>
#include "fir.h"

using namespace std;

FIR::FIR() : Game(L"FIR")
{
	memset(board, 0, sizeof(board));
	history.clear();
	player = true;
}

bool FIR::maingame()
{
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
			if (button_judge(m.x, m.y, r1) != 0)
			{
				if (event != button_judge(m.x, m.y, r1))
				{
					event = button_judge(m.x, m.y, r1);
					fillrectangle(r1[event - 1][0], r1[event - 1][1], r1[event - 1][2], r1[event - 1][3]);
				}
			}
			else
			{
				if (event != 0)
				{
					fillrectangle(r1[event - 1][0], r1[event - 1][1], r1[event - 1][2], r1[event - 1][3]);
					event = 0;
				}
			}
			break;
		case WM_LBUTTONDOWN:
			switch (button_judge(m.x, m.y, r1))
			{
			case 1:
				retract();
				FlushMouseMsgBuffer();
				break;
			case 2:
				return false;
			case 3:
				return true;
			default:
				if (m.x % 40 > 3 && m.x % 40 < 37 && m.x > 80 && m.x < 680 && \
					m.y % 40 > 3 && m.y % 40 < 37 && m.y > 80 && m.y < 680 && board[firxytono(m.x)][firxytono(m.y)] == 0)
				{
					if (ifwin(firxytono(m.x), firxytono(m.y), player))
					{
						nextstep(firxytono(m.x), firxytono(m.y));
						wstring message = (player ? wstring(L"白棋") : wstring(L"黑棋")) + L"赢了";
						MessageBox(NULL, message.c_str(), L"游戏结束", MB_ICONINFORMATION | MB_OK | MB_SYSTEMMODAL);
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
					nextstep(firxytono(m.x), firxytono(m.y));
				}
				FlushMouseMsgBuffer();
				break;
			}
			break;
		}
	}
}

void FIR::drawboard()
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
	rectangle(50, 50, 710, 710);
	setlinestyle(PS_SOLID, 3);
	rectangle(60, 60, 700, 700);
	setlinestyle(PS_SOLID);
	circle(380, 380, 2);
	for (i = 60 + 40; i < 700; i += 40)
	{
		line(i, 60, i, 700);
	}
	for (i = 60 + 40; i < 700; i += 40)
	{
		line(60, i, 700, i);
	}
	currentplayer();
	return;
}

void FIR::restartgame()
{
	memset(board, 0, sizeof(board));
	history.clear();
	player = true;
	return;
}

void FIR::nextstep(int x, int y)
{
	board[x][y] = (player ? 1 : -1);
	setrop2(R2_COPYPEN);
	setlinecolor(LIGHTBLUE);
	setlinestyle(PS_SOLID, 2);
	setfillcolor(player ? BLACK : WHITE);
	fillcircle(firnotoxy(x), firnotoxy(y), 13);
	if (history.size() > 0)
	{
		setlinecolor(BLACK);
		setfillcolor((player ? WHITE : BLACK));
		fillcircle(firnotoxy(history.back()[0]), firnotoxy(history.back()[1]), 13);
	}
	history.push_back({ x, y, (player ? 1 : -1) });
	player = !player;
	currentplayer();
	return;
}

bool FIR::ifwin(int x, int y, bool player)
{
	static const int dr[] = { -1, -1, 0, 1 };
	static const int dc[] = { 0, 1, 1, 1 };
	int r, c, r0, c0, cnt;
	c0 = x;
	r0 = y;
	bool isWin = false;
	for (int i = 0; i < 4; i++)
	{
		cnt = 1;
		r = r0 + dr[i];
		c = c0 + dc[i];
		while (isinside(r, c) && board[c][r] == (player ? 1 : -1))
		{
			cnt++;
			r += dr[i];
			c += dc[i];
		}
		r = r0 - dr[i];
		c = c0 - dc[i];
		while (isinside(r, c) && board[c][r] == (player ? 1 : -1))
		{
			cnt++;
			r -= dr[i];
			c -= dc[i];
		}
		if (cnt >= 5)
		{
			isWin = true;
			break;
		}
	}
	return isWin;
}

bool FIR::isinside(int x, int y) const
{
	return x >= 0 && x < 15 && y >= 0 && y < 15;
}

void FIR::currentplayer()
{
	setlinecolor(BLACK);
	setlinestyle(PS_SOLID, 3);
	setfillcolor(player ? BLACK : WHITE);
	fillcircle(850, 580, 95);
	return;
}

void FIR::retract()
{
	if (history.size() > 0)
	{
		player = !player;
		board[history.back()[0]][history.back()[1]] = 0;
		pointredraw(history.back()[0], history.back()[1]);
		history.pop_back();
	}
	return;
}

void FIR::pointredraw(int x, int y)
{
	int x0 = firnotoxy(x);
	int y0 = firnotoxy(y);
	setrop2(R2_COPYPEN);
	setlinecolor(WHITE);
	setfillcolor(WHITE);
	setlinestyle(PS_SOLID, 2);
	fillcircle(x0, y0, 13);
	setlinestyle(PS_SOLID);
	setlinecolor(BLACK);
	line(x0, y0 - 20, x0, y0 + 20);
	line(x0 - 20, y0, x0 + 20, y0);
	if (history.size() > 1)
	{
		setlinecolor(LIGHTBLUE);
		setlinestyle(PS_SOLID, 2);
		setfillcolor((player ? WHITE : BLACK));
		fillcircle(firnotoxy(history[history.size() - 2][0]), firnotoxy(history[history.size() - 2][1]), 13);
	}
	currentplayer();
	return;
}
