#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <chrono>
#include <thread>
#include <windows.h>
using namespace std;
using namespace std::chrono;

struct Cell {
    bool isMine = false;
    bool isRevealed = false;
    int adjacentMines = 0;
    int revealedBy = -1;
};

int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

bool isValid(int x, int y, int n) {
    return x >= 0 && x < n && y >= 0 && y < n;
}

void calculateAdjacency(vector<vector<Cell>>& board) {
    int n = board.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (!board[i][j].isMine) {
                int count = 0;
                for (int d = 0; d < 8; ++d) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (isValid(ni, nj, n) && board[ni][nj].isMine) count++;
                }
                board[i][j].adjacentMines = count;
            }
}

void revealCell(vector<vector<Cell>>& board, int x, int y, int player, int& revealedCount) {
    int n = board.size();
    if (!isValid(x, y, n) || board[x][y].isRevealed || board[x][y].isMine) return;

    board[x][y].isRevealed = true;
    board[x][y].revealedBy = player;
    revealedCount++;

    if (board[x][y].adjacentMines == 0) {
        for (int d = 0; d < 8; ++d) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            revealCell(board, nx, ny, player, revealedCount);
        }
    }
}

void printBoard(const vector<vector<Cell>>& board, bool showMines = false) {
    int size = board.size();
    cout << "\n    ";
    for (int i = 0; i < size; ++i) cout << setw(2) << i << " ";
    cout << "\n";

    for (int i = 0; i < size; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < size; ++j) {
            const Cell& cell = board[i][j];
            if (cell.isRevealed) {
                if (cell.isMine) cout << " * ";
                else if (cell.adjacentMines == 0) cout << " . ";
                else cout << " " << cell.adjacentMines << " ";
            } else {
                if (showMines && cell.isMine) cout << " * ";
                else cout << " # ";
            }
        }
        cout << "\n";
    }
}

void printInstructions() {
    cout << "\nWelcome to Minesweeper! \n";
    cout << "Rules:\n";
    cout << "1. The objective is to uncover all non-mine cells.\n";
    cout << "2. Click on a cell to reveal it.\n";
    cout << "3. A number will appear, showing how many mines are adjacent.\n";
    cout << "4. Avoid clicking on mines. If you do, the game is over.\n";
    cout << "5. Try to finish the game with the least number of moves!\n";
}

void startNewGame(int size, int mines, int players, vector<vector<Cell>>& board, vector<int>& playerScores) {
    int placed = 0;
    while (placed < mines) {
        int x = rand() % size;
        int y = rand() % size;
        if (!board[x][y].isMine) {
            board[x][y].isMine = true;
            placed++;
        }
    }

    calculateAdjacency(board);
    playerScores.assign(players, 0);
}

void timer(int seconds) {
    for (int i = 0; i < seconds; ++i) {
        cout << ".";
        Sleep(1000);  // Sleep() in milliseconds
    }
    cout << "\n";
}

void minesweeper() {
    srand(time(0));

    cout << "=============================\n";
    cout << "      MINESWEEPER GAME       \n";
    cout << "=============================\n\n";

    int size, mines, players;
    bool gameOver = false;

    printInstructions();

    while (true) {
        cout << "\nEnter board size (e.g., 10 for 10x10): ";
        cin >> size;

        cout << "Enter number of mines: ";
        cin >> mines;

        cout << "Enter number of players: ";
        cin >> players;

        if (mines >= size * size) {
            cout << " Too many mines! Try a smaller number.\n";
            continue;
        }

        vector<vector<Cell>> board(size, vector<Cell>(size));
        vector<int> playerScores(players, 0);

        startNewGame(size, mines, players, board, playerScores);

        int safeCells = size * size - mines;
        int revealedCount = 0;
        int currentPlayer = 0;

        while (!gameOver) {
            printBoard(board);
            cout << "\n-> Player " << currentPlayer + 1 << "'s turn\n";

            int x, y;
            cout << "Enter row and column (e.g., 2 3): ";
            cin >> x >> y;

            if (!isValid(x, y, size) || board[x][y].isRevealed) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            if (board[x][y].isMine) {
                cout << "\n!!BOOM!! Player " << currentPlayer + 1 << " hit a mine!\n";
                gameOver = true;
                printBoard(board, true);
                break;
            } else {
                revealCell(board, x, y, currentPlayer, revealedCount);
                playerScores[currentPlayer]++;
            }

            if (revealedCount == safeCells) {
                cout << "\nWINNER! All safe cells revealed!\n";
                gameOver = true;
                printBoard(board, true);
                break;
            }

            currentPlayer = (currentPlayer + 1) % players;

            cout << "Time elapsed for this round: ";
            timer(2);  
        }

        cout << "\n== FINAL SCORES ==\n";
        for (int i = 0; i < players; ++i) {
            cout << "Player " << i + 1 << ": " << playerScores[i] << " point(s)\n";
        }

        char restart;
        cout << "\nDo you want to play again? (y/n): ";
        cin >> restart;

        if (restart == 'n' || restart == 'N') {
            cout << "Thank you for playing Minesweeper! \n";
            break;
        } else {
            gameOver = false;
            startNewGame(size, mines, players, board, playerScores);
        }
    }

    return;
}