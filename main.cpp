#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
#include <cmath>
using namespace std;

mt19937 rng(random_device{}());

bool isValid(const vector<vector<int>>& g, int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (g[row][i] == num) return false;
        if (g[i][col] == num) return false;
    }
    int boxRow = (row / 3) * 3, boxCol = (col / 3) * 3;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (g[boxRow + r][boxCol + c] == num) return false;
    return true;
}

bool solveRandom(vector<vector<int>>& g) {
    for (int row = 0; row < 9; row++)
        for (int col = 0; col < 9; col++)
            if (g[row][col] == 0) {
                vector<int> nums(9);
                iota(nums.begin(), nums.end(), 1);
                shuffle(nums.begin(), nums.end(), rng);
                for (int num : nums) {
                    if (isValid(g, row, col, num)) {
                        g[row][col] = num;
                        if (solveRandom(g)) return true;
                        g[row][col] = 0;
                    }
                }
                return false;
            }
    return true;
}

void printGrid(const vector<vector<int>>& g) {
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0 && r != 0) cout << "------+-------+------\n";
        for (int c = 0; c < 9; c++) {
            if (c % 3 == 0 && c != 0) cout << "| ";
            cout << g[r][c] << " ";
        }
        cout << "\n";
    }
}

int main() {
    vector<vector<int>> g(9, vector<int>(9, 0));
    solveRandom(g);
    printGrid(g);
    return 0;
}
