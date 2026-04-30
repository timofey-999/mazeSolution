#include "Maze.h"
#include <iomanip>

void Maze::FindStart()
{
    int column{};
    for (auto cell : maze[0])
    {
        if (cell == (int)CellType::Space)
        {
            this->start.row = 0;
            this->start.column = column;
            this->maze[0][column] = (int)CellType::Start;
            return;
        }
        column++;
    }

    for (int row{ 1 }; row < maze.size(); row++)
    {
        if (maze[row][0] == (int)CellType::Space)
        {
            this->start.row = row;
            this->start.column = 0;
            this->maze[row][0] = (int)CellType::Start;
            return;
        }
    }
}

void Maze::FindAllFinishes()
{
    finishes.clear();
    int bottom = (int)maze.size() - 1;
    int right = (int)maze[0].size() - 1;

    for (int column = 0; column < maze[bottom].size(); column++)
    {
        if (maze[bottom][column] == (int)CellType::Space)
        {
            finishes.push_back(Cell{ bottom, column });
            maze[bottom][column] = (int)CellType::Finish;
        }
    }

    for (int row = 0; row < bottom; row++)
    {
        if (maze[row][right] == (int)CellType::Space)
        {
            finishes.push_back(Cell{ row, right });
            maze[row][right] = (int)CellType::Finish;
        }
    }
}

bool Maze::IsValidWay(Cell cell)
{
    size_t height{ maze.size() };
    size_t width{ maze[0].size() };

    if (cell.row < 0 || cell.row >= height || cell.column < 0 || cell.column >= width)
        return false;

    if (maze[cell.row][cell.column] == (int)CellType::Wall)
        return false;

    if (maze[cell.row][cell.column] == (int)CellType::Way)
        return false;

    return true;
}

bool Maze::NextWay(Cell cell, const Cell& targetFinish, std::vector<Cell>& currentWay)
{
    if (cell == targetFinish)
    {
        currentWay.push_back(cell);
        return true;
    }

    for (auto offset : offsets)
    {
        int orow = cell.row + offset.row;
        int ocolumn = cell.column + offset.column;

        if (IsValidWay(Cell{ orow, ocolumn }))
        {
            int originalValue = maze[cell.row][cell.column];
            maze[cell.row][cell.column] = (int)CellType::Way;
            currentWay.push_back(cell);

            if (NextWay(Cell{ orow, ocolumn }, targetFinish, currentWay))
                return true;

            currentWay.pop_back();
            maze[cell.row][cell.column] = originalValue;
        }
    }

    return false;
}

int Maze::WaveDistanceToFinish(const Cell& targetFinish)
{
    Matrix distance(maze.size(), std::vector<int>(maze[0].size(), -1));
    std::queue<Cell> q;

    distance[start.row][start.column] = 0;
    q.push(start);

    while (!q.empty())
    {
        Cell current = q.front();
        q.pop();

        if (current == targetFinish)
        {
            return distance[current.row][current.column];
        }

        for (auto offset : offsets)
        {
            int orow = current.row + offset.row;
            int ocolumn = current.column + offset.column;

            if (orow < 0 || orow >= (int)maze.size() || ocolumn < 0 || ocolumn >= (int)maze[0].size())
                continue;

            if (maze[orow][ocolumn] == (int)CellType::Wall)
                continue;

            if (distance[orow][ocolumn] == -1)
            {
                distance[orow][ocolumn] = distance[current.row][current.column] + 1;
                q.push(Cell{ orow, ocolumn });
            }
        }
    }

    return -1;
}

void Maze::ReconstructWay(const Cell& targetFinish, int distance, std::vector<Cell>& resultWay)
{
    Matrix dist(maze.size(), std::vector<int>(maze[0].size(), -1));
    std::queue<Cell> q;
    std::map<Cell, Cell> parent;

    dist[start.row][start.column] = 0;
    q.push(start);
    parent[start] = start;

    while (!q.empty())
    {
        Cell current = q.front();
        q.pop();

        if (current == targetFinish)
            break;

        for (auto offset : offsets)
        {
            int orow = current.row + offset.row;
            int ocolumn = current.column + offset.column;

            if (orow < 0 || orow >= (int)maze.size() || ocolumn < 0 || ocolumn >= (int)maze[0].size())
                continue;

            if (maze[orow][ocolumn] == (int)CellType::Wall)
                continue;

            if (dist[orow][ocolumn] == -1)
            {
                dist[orow][ocolumn] = dist[current.row][current.column] + 1;
                parent[Cell{ orow, ocolumn }] = current;
                q.push(Cell{ orow, ocolumn });
            }
        }
    }

    resultWay.clear();
    Cell current = targetFinish;
    while (!(current == start))
    {
        resultWay.push_back(current);
        current = parent[current];
    }
    resultWay.push_back(start);

    std::reverse(resultWay.begin(), resultWay.end());
}

char Maze::GetDirectionSymbol(int fromRow, int fromCol, int toRow, int toCol)
{
    int dr = toRow - fromRow;
    int dc = toCol - fromCol;

    if (dr == -1 && dc == 0) return (char)ConsoleType::WAY_VERTICAL;
    if (dr == 1 && dc == 0) return (char)ConsoleType::WAY_VERTICAL;
    if (dr == 0 && dc == -1) return (char)ConsoleType::WAY_HORIZONTAL;
    if (dr == 0 && dc == 1) return (char)ConsoleType::WAY_HORIZONTAL;

    return (char)ConsoleType::WAY_CROSS;
}

void Maze::DrawPath()
{
    if (way.size() < 2) return;

    std::vector<std::vector<char>> pathSymbols(maze.size(), std::vector<char>(maze[0].size(), ' '));

    for (size_t i = 0; i < way.size() - 1; i++)
    {
        Cell current = way[i];
        Cell next = way[i + 1];

        int dr = next.row - current.row;
        int dc = next.column - current.column;

        if (dr == -1 && dc == 0)
            pathSymbols[current.row][current.column] = (char)ConsoleType::WAY_VERTICAL;
        else if (dr == 1 && dc == 0)
            pathSymbols[current.row][current.column] = (char)ConsoleType::WAY_VERTICAL;
        else if (dr == 0 && dc == -1)
            pathSymbols[current.row][current.column] = (char)ConsoleType::WAY_HORIZONTAL;
        else if (dr == 0 && dc == 1)
            pathSymbols[current.row][current.column] = (char)ConsoleType::WAY_HORIZONTAL;
    }

    for (size_t i = 1; i < way.size() - 1; i++)
    {
        Cell prev = way[i - 1];
        Cell curr = way[i];
        Cell next = way[i + 1];

        int dr1 = curr.row - prev.row;
        int dc1 = curr.column - prev.column;
        int dr2 = next.row - curr.row;
        int dc2 = next.column - curr.column;

        if ((dr1 == -1 && dc1 == 0 && dr2 == 0 && dc2 == 1) ||
            (dr1 == 0 && dc1 == 1 && dr2 == -1 && dc2 == 0))
            pathSymbols[curr.row][curr.column] = (char)ConsoleType::WAY_UP_RIGHT;
        else if ((dr1 == -1 && dc1 == 0 && dr2 == 0 && dc2 == -1) ||
            (dr1 == 0 && dc1 == -1 && dr2 == -1 && dc2 == 0))
            pathSymbols[curr.row][curr.column] = (char)ConsoleType::WAY_UP_LEFT;
        else if ((dr1 == 1 && dc1 == 0 && dr2 == 0 && dc2 == 1) ||
            (dr1 == 0 && dc1 == 1 && dr2 == 1 && dc2 == 0))
            pathSymbols[curr.row][curr.column] = (char)ConsoleType::WAY_DOWN_RIGHT;
        else if ((dr1 == 1 && dc1 == 0 && dr2 == 0 && dc2 == -1) ||
            (dr1 == 0 && dc1 == -1 && dr2 == 1 && dc2 == 0))
            pathSymbols[curr.row][curr.column] = (char)ConsoleType::WAY_DOWN_LEFT;
        else if ((dr1 == -1 && dc1 == 0 && dr2 == 1 && dc2 == 0) ||
            (dr1 == 1 && dc1 == 0 && dr2 == -1 && dc2 == 0) ||
            (dr1 == 0 && dc1 == -1 && dr2 == 0 && dc2 == 1) ||
            (dr1 == 0 && dc1 == 1 && dr2 == 0 && dc2 == -1))
            pathSymbols[curr.row][curr.column] = (char)ConsoleType::WAY_CROSS;
    }

    for (int row = 0; row < (int)maze.size(); row++)
    {
        for (int col = 0; col < (int)maze[0].size(); col++)
        {
            CellType cellType{ (CellType)maze[row][col] };

            if (cellType == CellType::Start)
            {
                std::cout << " " << (char)ConsoleType::START;
            }
            else if (cellType == CellType::Finish)
            {
                std::cout << " " << (char)ConsoleType::FINISH;
            }
            else if (cellType == CellType::Wall)
            {
                std::cout << (char)ConsoleType::WALL;
                std::cout << (char)ConsoleType::WALL;
            }
            else if (pathSymbols[row][col] != ' ')
            {
                std::cout << " " << pathSymbols[row][col];
            }
            else if (cellType == CellType::Space)
            {
                std::cout << "  ";
            }
            else if (cellType == CellType::Way)
            {
                std::cout << "  ";
            }
            else
            {
                std::cout << "  ";
            }
        }
        std::cout << "\n";
    }
}

void Maze::GetMazeFile()
{
    auto currentPath = fs::current_path();
    auto dirIterator = fs::directory_iterator(currentPath);

    int position{};

    std::ranges::for_each(
        dirIterator,
        [&position](auto entry)
        {
            if (!entry.is_directory() && entry.path().extension() == ".maze")
                std::cout << ++position << ": " << entry.path().filename().string() << "\n";
        });

    std::cout << "Input number of file: ";
    std::cin >> position;

    std::string fileName;

    dirIterator = fs::directory_iterator(currentPath);

    std::ranges::for_each(
        dirIterator,
        [&fileName, &position](auto entry)
        {
            if (entry.path().extension() == ".maze" && !(--position))
                fileName = entry.path().filename().string();
        });

    this->fileName = fileName;
}

void Maze::GetMaze()
{
    std::ifstream fileMaze(this->fileName, std::ios::in);
    std::string lineMaze;

    while (std::getline(fileMaze, lineMaze))
    {
        std::vector<int> lineMatrixMaze;
        for (char symbol : lineMaze)
        {
            SymbolType st = (SymbolType)symbol;
            switch (st)
            {
            case SymbolType::Space:
                lineMatrixMaze.push_back((int)CellType::Space);
                break;
            case SymbolType::Wall:
                lineMatrixMaze.push_back((int)CellType::Wall);
                break;
            default:
                break;
            }
        }
        this->maze.push_back(lineMatrixMaze);
    }

    fileMaze.close();

    FindStart();
    FindAllFinishes();
}

void Maze::Show()
{
    for (auto line : maze)
    {
        for (auto cell : line)
        {
            CellType cellType{ (CellType)cell };
            switch (cellType)
            {
            case CellType::Space:
                std::cout << "  ";
                break;
            case CellType::Wall:
                std::cout << (char)ConsoleType::WALL;
                std::cout << (char)ConsoleType::WALL;
                break;
            case CellType::Start:
                std::cout << " S";
                break;
            case CellType::Finish:
                std::cout << " F";
                break;
            case CellType::Way:
                std::cout << " .";
                break;
            default:
                std::cout << "  ";
                break;
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void Maze::ShowWithPath()
{
    DrawPath();
    std::cout << "\n";

    if (this->way.size() > 0)
    {
        std::cout << "Way: ";
        for (auto wayCell : this->way)
            std::cout << wayCell << " ";
        std::cout << "\n";
    }
}

void Maze::WaveAlgorithm()
{
    Fronts fronts;
    bool isFinish{ true };
    bool isBreak{ false };
    bool frontCurrent{ false };
    int frontNumber{ 1 };
    Cell foundFinish;

    fronts[frontCurrent].push_back(this->start);

    while (true)
    {
        fronts[!frontCurrent].clear();

        for (auto frontCell : fronts[frontCurrent])
        {
            int crow{ frontCell.row };
            int ccolumn{ frontCell.column };

            for (auto offset : offsets)
            {
                int orow{ crow + offset.row };
                int ocolumn{ ccolumn + offset.column };
                if (orow < 0 || orow >= (int)maze.size() ||
                    ocolumn < 0 || ocolumn >= (int)maze[0].size())
                    continue;
                if (maze[orow][ocolumn] == (int)CellType::Space ||
                    maze[orow][ocolumn] == (int)CellType::Finish)
                {
                    fronts[!frontCurrent].push_back(Cell{ orow, ocolumn });
                    if (maze[orow][ocolumn] == (int)CellType::Finish)
                    {
                        maze[orow][ocolumn] = frontNumber;
                        foundFinish = Cell{ orow, ocolumn };
                        isBreak = true;
                        break;
                    }
                    maze[orow][ocolumn] = frontNumber;
                }
            }
            if (isBreak) break;
        }
        if (isBreak) break;
        if (fronts[!frontCurrent].size() == 0)
        {
            isFinish = false;
            break;
        }
        frontCurrent = !frontCurrent;
        frontNumber++;
    }

    if (!isFinish) return;

    this->way.clear();
    this->way.push_back(foundFinish);

    int currentNumber = maze[foundFinish.row][foundFinish.column];

    while (currentNumber > 1)
    {
        int wrow = this->way.back().row;
        int wcolumn = this->way.back().column;

        for (auto offset : offsets)
        {
            int orow = wrow + offset.row;
            int ocolumn = wcolumn + offset.column;
            if (orow < 0 || orow >= (int)maze.size() || ocolumn < 0 || ocolumn >= (int)maze[0].size())
                continue;
            if (maze[orow][ocolumn] == currentNumber - 1)
            {
                this->way.push_back(Cell{ orow, ocolumn });
                break;
            }
        }
        currentNumber--;
    }
    this->way.push_back(this->start);

    std::ranges::reverse(way);
}

void Maze::GreedyAlgorithm()
{
    if (finishes.empty()) return;

    for (auto& finish : finishes)
    {
        if (finish == start) continue;

        std::vector<Cell> currentWay;
        Matrix tempMaze = maze;

        auto result = NextWay(start, finish, currentWay);

        if (result)
        {
            way = currentWay;
            break;
        }

        maze = tempMaze;
    }
}

PathResult Maze::FindNearestExitWave()
{
    PathResult bestResult;
    bestResult.found = false;
    bestResult.steps = -1;

    Matrix originalMaze = maze;

    for (const auto& finish : finishes)
    {
        maze = originalMaze;

        int distance = WaveDistanceToFinish(finish);

        if (distance != -1)
        {
            if (!bestResult.found || distance < bestResult.steps)
            {
                bestResult.found = true;
                bestResult.finish = finish;
                bestResult.steps = distance;

                std::vector<Cell> resultWay;
                ReconstructWay(finish, distance, resultWay);
                bestResult.way = resultWay;
            }
        }
    }

    maze = originalMaze;

    if (bestResult.found)
    {
        this->way = bestResult.way;

        for (const auto& cell : bestResult.way)
        {
            if (maze[cell.row][cell.column] != (int)CellType::Start &&
                maze[cell.row][cell.column] != (int)CellType::Finish)
            {
                maze[cell.row][cell.column] = (int)CellType::Way;
            }
        }
    }

    return bestResult;
}

PathResult Maze::FindNearestExitGreedy()
{
    PathResult bestResult;
    bestResult.found = false;
    bestResult.steps = -1;

    Matrix originalMaze = maze;

    for (const auto& finish : finishes)
    {
        maze = originalMaze;

        std::vector<Cell> currentWay;

        if (NextWay(start, finish, currentWay))
        {
            int steps = (int)currentWay.size() - 1;

            if (!bestResult.found || steps < bestResult.steps)
            {
                bestResult.found = true;
                bestResult.finish = finish;
                bestResult.way = currentWay;
                bestResult.steps = steps;
            }
        }
    }

    maze = originalMaze;

    if (bestResult.found)
    {
        this->way = bestResult.way;

        for (const auto& cell : bestResult.way)
        {
            if (maze[cell.row][cell.column] != (int)CellType::Start &&
                maze[cell.row][cell.column] != (int)CellType::Finish)
            {
                maze[cell.row][cell.column] = (int)CellType::Way;
            }
        }
    }

    return bestResult;
}
