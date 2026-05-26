#include "grid.h"
#include<iostream>
#include "colors.h"

using namespace std;
Grid :: Grid(){
    numRows = 20;
    numCols = 10;
    gridSize = 30;
    initialise();
    colors = GetCellColors();
}

void Grid :: initialise(){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            grid[i][j] = 0;
        }
    }
}

void Grid :: Print(){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            cout << grid[i][j] << " ";
        }
        cout << "\n";
    }

}

bool Grid::isCellOutside(int row, int col)
{
    if(row >= -2 &&  row < numRows && col >= 0 && col < numCols){
        return false;
    }
    return true;
}

bool Grid::isCellEmpty(int row, int colu)
{
    if(grid[row][colu] == 0){
        return true;
    }
    return false;
}

void Grid ::Draw()
{
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            int cellValue = grid[i][j];
            DrawRectangle(j * gridSize +11,  i * gridSize + 11, gridSize - 1, gridSize -1, colors[cellValue]);
        }
    }
}

int Grid::clearFullRows()
{
    int completed = 0;
    for(int row = numRows-1; row >= 0; row--){

        if(isRowFull(row)){
            clearRow(row);
            completed++;
        }
        else if(completed > 0){
            MoveRowDown(row, completed);
        }
    }
    return completed;
}

bool Grid::isRowFull(int row)
{
    for(int colum = 0; colum < numCols; colum++){
        if(grid[row][colum] == 0){
            return false;
        }
    }
    return true;
}

void Grid::clearRow(int row)
{
    for(int colum = 0; colum < numCols; colum++){
        grid[row][colum] = 0;
    }
}

void Grid::MoveRowDown(int row, int numRowsi)
{
    for(int colum = 0; colum < numCols; colum++){
        grid[row + numRowsi][colum] = grid[row][colum];
        grid[row][colum] = 0;
    }
}
