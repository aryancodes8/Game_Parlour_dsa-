#include <iostream>
#include <thread>
#include <chrono>
#include "pathfinder.h"
#include "mine_sweeper.h"
#include "sudoku.h"
using namespace std;


int main() {
    int choice;
    while (true) {
        cout << "\n=== Game Parlour ===\n";
        cout << "1. Sudoku\n";
        cout << "2. Minesweeper\n";
        cout << "3. Pathfinder\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                sudoku_solver();
                break;    
            case 2:
                minesweeper();
                break;
            case 3:
                pathfinder();
                break;
            case 4:
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}