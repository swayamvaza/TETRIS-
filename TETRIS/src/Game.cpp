#include "Game.h"
#include<random>
 Game :: Game(){

    grid = Grid();
    blocks = GetallBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    score = 0;
    InitAudioDevice();
    music = LoadMusicStream("music/BGM.mp3.ogg");
    PlayMusicStream(music);
    rotateS = LoadSound("music/rotate.wav");
    clearS = LoadSound("music/rowclear.wav");
}


 Game :: ~Game(){
    UnloadSound(rotateS);
    UnloadSound(clearS);
    UnloadMusicStream(music);
    CloseAudioDevice();
 }


Block Game :: getRandomBlock(){
    if(blocks.empty()){
        blocks = GetallBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;

}

vector<Block> Game :: GetallBlocks(){
        return  {Iblock(), Jblock(), Tblock(), Sblock(), Oblock(), Lblock(), Zblock()};
}

void Game :: Draw(){
    grid.Draw();
    currentBlock.Draw(11, 11);
    nextBlock.Draw(270, 270);
}

void Game::handleInput()
{
    int keyPressed = GetKeyPressed();
    if(gameOver && keyPressed){
        gameOver = false;
        Reset();
    }
    switch (keyPressed)
    {
    case KEY_LEFT:
        MoveBlockLeft();
        break;
    case KEY_RIGHT:
        MoveBlockRight();
        break;
    case KEY_DOWN:
        MoveBlockDown();
        UpdateScore(0, 1);
        break;
    case KEY_UP:
        RotateBlock();
        break;
    default:
        break;
    }
}

void Game :: MoveBlockLeft(){
    if(!gameOver){
        currentBlock.Move(0, -1);
        if(isBlockOutside() || BlockFits() == false){
            currentBlock.Move(0, 1);
        }
    }

}
void Game :: MoveBlockRight(){
    if(!gameOver){
        currentBlock.Move(0, 1);
        if(isBlockOutside() || BlockFits() == false){
            currentBlock.Move(0, -1);
        }
    }
}
void Game :: MoveBlockDown(){
    if(!gameOver){
        currentBlock.Move(1, 0);
        if(isBlockOutside() || BlockFits() == false){
            currentBlock.Move(-1, 0);
            LockBlock();
        }
    }
}

void Game::UpdateScore(int completedrows, int movedownpoints)
{
    switch (completedrows)
    {
    case 1:
        score += 100;
        break;
    case 2:
        score += 200;
        break;
    case 3:
        score += 500;
        break;
    default:
        break;
    }
    score += movedownpoints;
}

void Game::RotateBlock()
{
    currentBlock.Rotate();
    if(isBlockOutside() || BlockFits() == false){
        currentBlock.UndoRotate();
    }
    else{
        PlaySound(rotateS);
    }
}


bool Game::isBlockOutside()
{
    vector<position> tiles = currentBlock.GetCellPosition();
    for(position item : tiles){
        if(grid.isCellOutside(item.row, item.column)){
            return true;
        }
    }
    return false;
}

void Game::LockBlock()
{
    vector<position> tiles = currentBlock.GetCellPosition();
    for(position item : tiles){
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    currentBlock = nextBlock;
    if(BlockFits() == false){
        gameOver = true;
    }
    nextBlock = getRandomBlock();
    int clearedRows = grid.clearFullRows();
    if(clearedRows > 0){
        PlaySound(clearS);
        UpdateScore(clearedRows, 0);
    }
}

bool Game::BlockFits()
{
    vector<position> tiles = currentBlock.GetCellPosition();
    for(position item : tiles){
        if(grid.isCellEmpty(item.row, item.column) == false){
            return false;
        }
    }
    return true;
}

void Game::Reset()
{
    grid.initialise();
    blocks = GetallBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    score = 0;

}
