#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

// ====================== DESIGN ELEMENTS ======================
void printheader() {
    cout << "\n============================================\n";
    cout << "           SUDOKU SOLVER & GENERATOR        \n";
    cout << "============================================\n";
}

void printMenu() {
    cout << "\nMAIN MENU:\n";
    cout << "1. Generate a new Sudoku puzzle\n";
    cout << "2. Solve an existing Sudoku puzzle\n";
    cout << "3. Exit\n";
    cout << "Enter your choice (1-3): ";
}

void printgrid(const vector<vector<int>>& grid) {
    cout << "\n+-------+-------+-------+\n";
    for (int i = 0; i < 9; i++) {
        cout << "| ";
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] == 0) {
                cout << ". ";
            } else {
                cout << grid[i][j] << " ";
            }
            if (j % 3 == 2) cout << "| ";
        }
        cout << "\n";
        if (i % 3 == 2) {
            cout << "+-------+-------+-------+\n";
        }
    }
}

// ====================== SUDOKU SOLVER ======================
bool isSafe(const vector<vector<int>>& mat, int row, int col, int num) {
    for (int x = 0; x < 9; x++) {
        if (mat[row][x] == num || mat[x][col] == num) {
            return false;
        }
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (mat[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solveSudokuRec(vector<vector<int>>& mat, int row, int col) {
    if (row == 9 - 1 && col == 9) {
        return true;
    }

    if (col == 9) {
        row++;
        col = 0;
    }

    if (mat[row][col] != 0) {
        return solveSudokuRec(mat, row, col + 1);
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(mat, row, col, num)) {
            mat[row][col] = num;
            if (solveSudokuRec(mat, row, col + 1)) {
                return true;
            }
            mat[row][col] = 0;
        }
    }
    return false;
}

bool solveSudoku(vector<vector<int>>& mat) {
    return solveSudokuRec(mat, 0, 0);
}

// ====================== SUDOKU GENERATOR ======================
void fillDiagonalBoxes(vector<vector<int>>& grid) {
    for (int box = 0; box < 9; box += 3) {
        vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        random_shuffle(nums.begin(), nums.end());
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                grid[box + i][box + j] = nums[i * 3 + j];
            }
        }
    }
}

bool generateSudoku(vector<vector<int>>& grid, int difficulty) {
    fillDiagonalBoxes(grid);
    
    if (!solveSudoku(grid)) {
        return false;
    }

    int cellsToRemove;
    switch (difficulty) {
        case 1: cellsToRemove = 40; break; 
        case 2: cellsToRemove = 50; break; 
        case 3: cellsToRemove = 60; break; 
        default: cellsToRemove = 50;
    }

    while (cellsToRemove > 0) {
        int row = rand() % 9;
        int col = rand() % 9;
        
        if (grid[row][col] != 0) {
            int backup = grid[row][col];
            grid[row][col] = 0;
            
            vector<vector<int>> temp = grid;
            if (!solveSudoku(temp)) {
                grid[row][col] = backup;
            } else {
                cellsToRemove--;
            }
        }
    }
    return true;
}

// ====================== MAIN PROGRAM ======================
void solveExistingPuzzle() {
    vector<vector<int>> mat(9, vector<int>(9, 0));
    
    cout << "\nEnter your Sudoku puzzle (use 0 for empty cells):\n";
    for (int i = 0; i < 9; i++) {
        cout << "Row " << i+1 << ": ";
        for (int j = 0; j < 9; j++) {
            cin >> mat[i][j];
        }
    }
    
    cout << "\nYour puzzle:";
    printgrid(mat);
    
    if (solveSudoku(mat)) {
        cout << "\nSolution:";
        printgrid(mat);
    } else {
        cout << "\nNo solution exists for this puzzle.\n";
    }
}

void generateNewPuzzle() {
    vector<vector<int>> mat(9, vector<int>(9, 0));
    
    cout << "\nSelect difficulty level:";
    cout << "\n1. Easy\n2. Medium\n3. Hard\n";
    cout << "Your choice (1-3): ";
    
    int difficulty;
    cin >> difficulty;
    
    if (difficulty < 1 || difficulty > 3) {
        cout << "Invalid choice. Using Medium difficulty.\n";
        difficulty = 2;
    }
    
    if (generateSudoku(mat, difficulty)) {
        cout << "\nGenerated Sudoku puzzle:";
        printgrid(mat);
        
        cout << "\nDo you want to see the solution? (y/n): ";
        char choice;
        cin >> choice;
        
        if (choice == 'y' || choice == 'Y') {
            vector<vector<int>> solution = mat;
            if (solveSudoku(solution)) {
                cout << "\nSolution:";
                printgrid(solution);
            }
        }
    } else {
        cout << "Failed to generate a valid Sudoku puzzle.\n";
    }
}

void sudoku_solver() {
    srand(time(0)); 
    
    while (true) {
        printheader();
        printMenu();
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1:
                generateNewPuzzle();
                break;
            case 2:
                solveExistingPuzzle();
                break;
            case 3:
                cout << "\nThank you for using the Sudoku Solver & Generator!\n";
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
    
    return;
}

