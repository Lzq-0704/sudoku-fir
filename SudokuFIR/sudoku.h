#pragma once

#include "game.h"
#include <vector>

class Sudoku : public Game
{
public:
	Sudoku();
private:
	bool maingame();
	void drawboard();
	void restartgame();
	void generatefinalanswer();
	int trygeneratefinalanswer();
	std::vector<int> getplaceableList(int num, int gong);
	bool iscollide(int number, int gong, int pos);
	void addnum(int number, int gong, int pos);
	void removenum(int number, int gong);
	void notifyallnum(int gong, int pos, bool isAdd);
	void resetplaceable(int num, int gong);
	void resetdata();
	void resulttoanswer(int result[9][9]);
	void inputdifficulty();

	int result[9][9];
	bool placeable[9][9][9];
	int steppos[9][9];
	int answer[9][9];
	int finalanswer[9][9];
	int resultnumber;
	int data[9][9];
	std::vector<std::vector<int>> history;
};
