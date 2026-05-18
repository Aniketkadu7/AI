#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class NQueensSolver {
private:
    int n;                 // Size of the chessboard (n x n)
    vector<int> rows;      // Stores the column position of the queen for each row

    // Private helper function to check if placing a queen is safe
    bool isValid(int row, int col) {
        for (int i = 0; i < row; i++) {
            // Check for same column or same diagonal
            if (rows[i] == col || abs(row - i) == abs(col - rows[i])) {
                return false;
            }
        }
        return true;
    }

    // Private recursive function to solve the problem using backtracking
    void solveRecursive(int level) {
        // Base case: All queens are placed successfully
        if (level == n) {
            printSolution();
            return;
        }

        // Try placing a queen in each column of the current row (level)
        for (int i = 0; i < n; i++) {
            if (isValid(level, i)) {
                rows[level] = i;           // Place queen
                solveRecursive(level + 1); // Recurse for the next row
                rows[level] = -1;          // Backtrack
            }
        }
    }

    // Private helper to print a valid configuration
    void printSolution() {
        for (int x : rows) {
            cout << x << " ";
        }
        cout << endl;
    }

public:
    // Constructor to initialize the board size and the tracking array
    NQueensSolver(int size) {
        n = size;
        rows.assign(n, -1);
    }

    // Public method to trigger the solving process
    void solve() {
        solveRecursive(0);
    }
};

int main() {
    int n;
    cout << "Enter the size of the board (N): ";
    cin >> n; 

    // Create an object of the solver class
    NQueensSolver solver(n);

    // Call the public method to solve and print all arrangements
    cout << "Valid arrangements (column indices for each row):" << endl;
    solver.solve();

    return 0;
}