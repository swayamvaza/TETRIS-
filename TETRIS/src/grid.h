#pragma once
#include<vector>
#include<raylib.h>
using namespace std;

class Grid{
public:
    Grid();
    void initialise();
    void Print();
    int grid[20][10];
    bool isCellEmpty(int row, int colu);
    bool isCellOutside(int row, int col);
    void Draw();
    int clearFullRows();
private:
    bool isRowFull(int row);
    void clearRow(int row);
    void MoveRowDown(int row, int numRowsi);
    int numRows, numCols, gridSize;
    vector<Color> colors;
};