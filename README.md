# 数独 & 五子棋

基于 EasyX 图形库的双人小游戏合集。包含数独生成（部分完成）和完整的五子棋对弈。

## 功能

- **数独** — 数独谜题生成器（含回溯求解算法，功能部分完成）
- **五子棋** — 完整的 15×15 棋盘五子连珠对弈，支持悔棋、重开
- 渐变启动界面，按钮交互

## 开发环境

- Visual Studio 2022 (v143)
- Windows 10 SDK
- EasyX 图形库

## 目录

```
SudokuFIR/game.h/cpp    — Game 基类与全局工具函数
SudokuFIR/sudoku.h/cpp  — 数独类（未完成）
SudokuFIR/fir.h/cpp     — 五子棋类（已完成）
SudokuFIR/main.cpp      — 程序入口与菜单界面
```

## 运行

打开 `数独-五子棋.sln`，配置 EasyX 环境后编译运行。