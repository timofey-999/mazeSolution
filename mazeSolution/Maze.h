#pragma once
#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <filesystem>
#include <algorithm>
#include <fstream>
#include <queue>
#include <map>
#include "Cosole.h"

struct Cell
{
    int row{};
    int column{};

    friend bool operator==(const Cell& left, const Cell& right)
    {
        return (left.row == right.row && left.column == right.column);
    }

    friend bool operator!=(const Cell& left, const Cell& right)
    {
        return !(left == right);
    }

    friend std::ostream& operator<<(std::ostream& out, const Cell& cell)
    {
        out << "(" << cell.row << "," << cell.column << ")";
        return out;
    }
};

struct PathResult
{
    bool found{ false };
    Cell finish;
    std::vector<Cell> way;
    int steps{ 0 };
};

using Matrix = std::vector<std::vector<int>>;
using Front = std::vector<Cell>;
using Fronts = std::array<Front, 2>;

namespace fs = std::filesystem;

enum class CellType
{
    Space = 0,
    Wall = -1,
    Start = -2,
    Finish = -3,
    Way = 1
};

enum class SymbolType
{
    Space = ' ',
    Wall = '#',
};

enum ConsoleType
{
    SPACE = 32,
    WALL = 178,
    WAY_HORIZONTAL = 196,
    WAY_VERTICAL = 179,
    WAY_CROSS = 197,
    WAY_UP_RIGHT = 191,
    WAY_UP_LEFT = 218,
    WAY_DOWN_RIGHT = 217,
    WAY_DOWN_LEFT = 192,
    START = 83,
    FINISH = 70
};

class Maze
{
    Matrix maze;
    std::string fileName;
    Cell start;
    std::vector<Cell> finishes;
    std::vector<Cell> way;
    const std::vector<Cell> offsets{ { -1, 0 }, { 0, 1 }, { 1, 0 }, { 0, -1 } };

    void FindStart();
    void FindAllFinishes();
    bool IsValidWay(Cell cell);
    bool NextWay(Cell cell, const Cell& targetFinish, std::vector<Cell>& currentWay);
    int WaveDistanceToFinish(const Cell& targetFinish);
    void ReconstructWay(const Cell& targetFinish, int distance, std::vector<Cell>& resultWay);
    char GetDirectionSymbol(int fromRow, int fromCol, int toRow, int toCol);
    void DrawPath();

public:
    void GetMazeFile();
    void GetMaze();
    void Show();
    void ShowWithPath();
    void WaveAlgorithm();
    void GreedyAlgorithm();
    PathResult FindNearestExitWave();
    PathResult FindNearestExitGreedy();
};




