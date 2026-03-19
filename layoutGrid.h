#include<raylib.h>
#include<vector>
using namespace std;

class layoutGrid{
private:
    int rows;
    int columns;
    int gridSize;
    vector<Color> colors;
    bool isRowComplete(int row);
    void clearRow(int row);
    void moveRowDown(int row, int rows);
public:
    int offsetX;
    int offsetY;
    layoutGrid();
    int grid[20][10];
    void initialization();
    void print();
    void draw();
    bool isOutsideGrid(int row, int column);
    bool isCellEmpty(int row, int column);
    int clearFullRows();
};