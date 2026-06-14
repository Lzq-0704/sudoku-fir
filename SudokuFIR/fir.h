#pragma once

#include "game.h"
#include <vector>

class FIR : public Game
{
public:
	FIR();
private:
	bool maingame();
	void drawboard();
	void restartgame();
	void nextstep(int x, int y);
	bool ifwin(int x, int y, bool player);
	bool isinside(int x, int y) const;
	void currentplayer();
	void retract();
	void pointredraw(int x, int y);

	int board[16][16];
	std::vector<std::vector<int>> history;
	bool player;
};
