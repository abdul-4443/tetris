#include"colors.h"

const Color gold =   {255, 215, 0,   255};
const Color white =  {255, 255, 255, 255};
const Color red =    {232, 18,  18,  255};
const Color green =  {47,  230, 23,  255};
const Color purple = {166, 0,   247, 255};
const Color blue =   {10,  80,  200, 255};
const Color pink =   {255, 160, 200, 255};
const Color cyan =   {20,  200, 200, 255};
const Color Shady =  {100, 100, 100, 255};

vector<Color> GetCellColors(){
    return {gold, white, red, green, purple, blue, pink, cyan};
}