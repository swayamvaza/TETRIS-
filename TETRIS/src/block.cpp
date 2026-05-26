#include "block.h"

Block :: Block(){
    cellSize = 30;
    rotattionState = 0;
    colors = GetCellColors();
    rowOffset = 0;
    columnOffset = 0;
}

void Block :: Draw(int rowoff, int coloff){
    vector<position> tiles = GetCellPosition();
    for(position item : tiles){
        DrawRectangle(item.column * cellSize + rowoff, item.row * cellSize + coloff, cellSize - 1, cellSize - 1, colors[id]);
    }
}

void Block :: Move(int row, int columns){
    rowOffset += row;
    columnOffset += columns;
}

vector<position> Block :: GetCellPosition(){
    vector<position> tiles = cells[rotattionState];
    vector<position> moveTiles;
    for(position item : tiles){
        position newPos = position(item.row + rowOffset, item.column + columnOffset);
        moveTiles.push_back(newPos);

    }
    return moveTiles;
}

void Block::Rotate()
{
    rotattionState++;
    if(rotattionState == (int)cells.size()){
        rotattionState = 0;
    }
}

void Block::UndoRotate()
{
    rotattionState--;
    if(rotattionState == - 1){
        rotattionState = (int)cells.size() - 1;
    }
}
