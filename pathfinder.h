#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <windows.h>
#include <thread>
#include <chrono>


using namespace std;

const int FREE = 0;
const int BLOCK = 1;
const int PATH = 2;

void delay(int ms = 1000) {
    Sleep(ms); 
}

void printHeader() {
    cout << "\n";
    cout << "==============================\n";
    cout << "       PATHFINDER GAME       \n";
    cout << "==============================\n";
    cout << "Legend:\n";
    cout << " 0 = Free Space\n";
    cout << " 1 = Blocker / Wall\n";
    cout << " 2 = Correct Path (Solved)\n";
    cout << "==============================\n";
    cout << endl;
}

void printGrid(const vector<vector<int>>& grid) {
    cout << "Maze Layout:\n";
    for (const auto& row : grid) {
        for (int cell : row) {
            if (cell == FREE) cout << setw(2) << "0";
            else if (cell == BLOCK) cout << setw(2) << "1";
            else if (cell == PATH) cout << setw(2) << "2";
        }
        cout << "\n";
    }
    cout << endl;
}

bool isSafe(int r, int c, const vector<vector<int>>& maze, const vector<vector<bool>>& visited) {
    return r >= 0 && r < maze.size() && c >= 0 && c < maze[0].size() &&
           maze[r][c] != BLOCK && !visited[r][c];
}

bool solveMaze(const vector<vector<int>>& maze,
               vector<vector<int>>& solution,
               vector<vector<bool>>& visited,
               int r, int c, int endR, int endC) {
    if (r == endR && c == endC) {
        solution[r][c] = PATH;
        return true;
    }

    if (isSafe(r, c, maze, visited)) {
        visited[r][c] = true;
        solution[r][c] = PATH;

        int dr[] = {1, 0, -1, 0};
        int dc[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (solveMaze(maze, solution, visited, nr, nc, endR, endC))
                return true;
        }

        solution[r][c] = FREE;
        visited[r][c] = false;
    }
    return false;
}

void generateMaze(vector<vector<int>>& maze, int blockCount, pair<int, int> start, pair<int, int> end) {
    int rows = maze.size(), cols = maze[0].size();
    srand(time(0));

    while (blockCount > 0) {
        int r = rand() % rows;
        int c = rand() % cols;

        if ((r != start.first || c != start.second) &&
            (r != end.first || c != end.second) &&
            maze[r][c] == FREE) {
            maze[r][c] = BLOCK;
            blockCount--;
        }
    }
}

bool isAdjacent(pair<int, int> a, pair<int, int> b) {
    int dr = abs(a.first - b.first);
    int dc = abs(a.second - b.second);
    return (dr + dc == 1);
}

void pathfinder() {
    printHeader();

    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    cout << "\nGrid will be " << rows << " x " << cols << "\n\n";
    vector<vector<int>> maze(rows, vector<int>(cols, FREE));

    pair<int, int> start, end;
    cout << "Enter START position (row and column): ";
    cin >> start.first >> start.second;
    cout << "Enter END position (row and column): ";
    cin >> end.first >> end.second;

    int blockCount = (rows * cols) / 4;
    generateMaze(maze, blockCount, start, end);

    cout << "\n Generating Maze with random blocks...\n";
    delay(1500);
    printGrid(maze);

    int stepCount;
    cout << " Enter number of steps in your proposed path: ";
    cin >> stepCount;

    vector<pair<int, int>> path(stepCount);
    cout << " Enter your path points (row col):\n";
    for (int i = 0; i < stepCount; ++i) {
        cout << "Step " << i + 1 << ": ";
        cin >> path[i].first >> path[i].second;
    }

    cout << "\n Validating your path...\n";
    delay(1000);
    bool valid = true;

    if (path.front() != start || path.back() != end) {
        valid = false;
        cout << " Start or end position does not match input.\n";
    }

    for (int i = 0; i < stepCount; ++i) {
        int r = path[i].first;
        int c = path[i].second;

        if (r < 0 || r >= rows || c < 0 || c >= cols || maze[r][c] == BLOCK) {
            valid = false;
            cout << " Invalid step at (" << r << "," << c << "). It is out of bounds or blocked.\n";
            break;
        }

        if (i > 0 && !isAdjacent(path[i - 1], path[i])) {
            valid = false;
            cout << " Step " << i + 1 << " is not adjacent to previous step.\n";
            break;
        }
    }

    if (valid) {
        cout << "\n Your path is correct!\n";
        cout << "🚶 Steps taken: " << (stepCount - 1) << "\n";
    } else {
        cout << "\n Your path is incorrect.\n";

        vector<vector<int>> solution = maze;
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        cout << "\n Finding the correct path...\n";
        delay(1500);
        bool solved = solveMaze(maze, solution, visited, start.first, start.second, end.first, end.second);

        if (solved) {
            cout << "\n Solved! Here's the correct path shown with 2s:\n";
            printGrid(solution);
        } else {
            cout << "\n No possible path found from start to end!\n";
        }
    }

    cout << "\n Thank you for playing Pathfinder!\n";
    cout << "=====================================\n";
    return ;
}