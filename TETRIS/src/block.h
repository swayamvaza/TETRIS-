#pragma once
#include<map>
#include<vector>
#include "position.h"
#include "colors.h"
using namespace std;

class Block
{
public:
    Block();
    void Draw(int rowoff, int coloff);
    void Move(int row, int columns);
    vector<position> GetCellPosition();
    int id;
    void Rotate();
    void UndoRotate();
    map<int, vector<position>> cells; 

private:
    int cellSize;
    int rotattionState;
    vector<Color> colors;
    int rowOffset, columnOffset;
};
