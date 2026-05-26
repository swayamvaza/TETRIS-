S#include "colors.h"

#include<vector>
using namespace std;

const Color white = WHITE;
const Color green = GREEN;
const Color red = RED;
const Color orange = ORANGE;
const Color yellow =YELLOW;
const Color purple = PURPLE; 
const Color blue = BLUE;
const Color pink = PINK;

 
vector<Color> GetCellColors(){
    return {white, green, red, orange, yellow, purple, blue, pink}; 
}