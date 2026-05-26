#pragma once
#include "grid.h"
#include "blocks.cpp"

class Game{
public:
    Game();
    ~Game();
    void Draw();
    void handleInput();
    void MoveBlockDown();
    bool gameOver = false;
    int score;
    Music music;
private:
    Block getRandomBlock();
    vector<Block> GetallBlocks();
    void MoveBlockLeft();
    void MoveBlockRight();
    void RotateBlock();
    void UpdateScore(int completedrows, int movedownpoints);
    void LockBlock();
    void Reset();
    bool isBlockOutside();
    bool BlockFits();
    Grid grid;
    vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    Sound rotateS;
    Sound clearS;
    };