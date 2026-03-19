#include"layoutGrid.h"
#include"childBlockClasses.cpp"

class game{
private:
    parentBlockClass currentBlock;
    parentBlockClass upcomingBlock;
    vector<parentBlockClass> blocks;
    parentBlockClass getRandomBlock();
    vector<parentBlockClass> getAllBlocks();
    layoutGrid grid;
    int level;
    int totalRowsCompleted;
    double fallInterval;
    bool isOutsideGrid();
    bool blockFits();
    void moveLeft();
    void moveRight();
    void antiRotate();
    void lockBlock();
    void rotate();
    void Reset();
    void updateScore(int linesCleared, int moveDownPoints);
    Sound gameOverSound;
    Sound gameRowCompleteSound;
public:
    game();
    ~game();
    void draw(int gridOffsetX, int gridOffsetY, int panelX, int nextPieceY);
    void userInput();
    void moveDown();
    void handlingSounds();
    double getFallInterval();
    int getLevel();
    int getTotalRows();
    bool gameOverSoundPlayed;
    bool gameOver;
    int score;
    Music music;
    Color getBackGroundColor();
    friend void drawGameUI(Font& font, game& g, int sw, int sh);
};