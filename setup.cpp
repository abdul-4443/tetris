#include"setup.h"
#include<random>

game::game(){
    grid = layoutGrid();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    upcomingBlock = getRandomBlock();
    gameOver = false;
    gameOverSoundPlayed = false;
    score = 0;
    level = 1;
    totalRowsCompleted = 0;
    fallInterval = 0.8;
    InitAudioDevice();
    music = LoadMusicStream("gameTheme.mp3");
    PlayMusicStream(music);
    gameRowCompleteSound = LoadSound("rowComplete.mp3");
    gameOverSound = LoadSound("gameOver.mp3");
}

double game::getFallInterval(){
    return fallInterval;
}

int game::getLevel(){
    return level;
}

int game::getTotalRows(){
    return totalRowsCompleted;
}

Color game::getBackGroundColor(){
    return BLACK;
}

game::~game(){
    UnloadSound(gameRowCompleteSound);
    UnloadSound(gameOverSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
}

parentBlockClass game::getRandomBlock(){
    if(blocks.empty()){
        blocks = getAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    parentBlockClass block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

vector<parentBlockClass> game::getAllBlocks(){
    return {I_block(), J_block(), L_block(), O_block(), S_block(), T_block(), Z_block()};
}

void game::draw(int gridOffsetX, int gridOffsetY, int panelX, int nextPieceY){
    grid.offsetX = gridOffsetX;
    grid.offsetY = gridOffsetY;
    grid.draw();
    currentBlock.draw(gridOffsetX, gridOffsetY);

    int panelW = 220;
    int panelH = 150;
    int blockSize = 30;

    vector<position> tiles = upcomingBlock.getCellPosition();
    int minRow = tiles[0].row, maxRow = tiles[0].row;
    int minCol = tiles[0].column, maxCol = tiles[0].column;
    for(position p : tiles){
        if(p.row < minRow) minRow = p.row;
        if(p.row > maxRow) maxRow = p.row;
        if(p.column < minCol) minCol = p.column;
        if(p.column > maxCol) maxCol = p.column;
    }
    int pieceW = (maxCol - minCol + 1) * blockSize;
    int pieceH = (maxRow - minRow + 1) * blockSize;
    int offsetX = panelX + (panelW - pieceW) / 2 - minCol * blockSize;
    int offsetY = nextPieceY + (panelH - pieceH) / 2 - minRow * blockSize;
    upcomingBlock.draw(offsetX, offsetY);
}

void game::userInput(){
    int keyPressed = GetKeyPressed();
    switch(keyPressed){
    case KEY_LEFT:
        moveLeft();
        break;
    case KEY_RIGHT:
        moveRight();
        break;
    case KEY_UP:
        rotate();
        break;
    case KEY_DOWN:
        updateScore(0, 1);
        moveDown();
        break;
    }
}

void game::moveLeft(){
    if(!gameOver){
        currentBlock.movement(0, -1);
        if(isOutsideGrid() || blockFits() == false){
            currentBlock.movement(0, 1);
        }
    }
}

void game::moveRight(){
    if(!gameOver){
        currentBlock.movement(0, 1);
        if(isOutsideGrid() || blockFits() == false){
            currentBlock.movement(0, -1);
        }
    }
}

void game::moveDown(){
    if(!gameOver){
        currentBlock.movement(1, 0);
        if(isOutsideGrid() || blockFits() == false){
            currentBlock.movement(-1, 0);
            lockBlock();
        }
    }
}

bool game::isOutsideGrid(){
    vector<position> tiles = currentBlock.getCellPosition();
    for(position item: tiles){
        if(grid.isOutsideGrid(item.row, item.column)){
            return true;
        }
    }
    return false;
}

void game::rotate(){
    if(!gameOver){
        currentBlock.rotate();
        if(isOutsideGrid() || blockFits() == false){
            currentBlock.antiRotate();
        }
    }
}

void game::lockBlock(){
    vector<position> tiles = currentBlock.getCellPosition();
    for(position item: tiles){
        if(item.row >= 0){
            grid.grid[item.row][item.column] = currentBlock.id;
        }
    }
    currentBlock = upcomingBlock;
    if(blockFits() == false){
        gameOver = true;
        gameOverSoundPlayed = false;
    }
    upcomingBlock = getRandomBlock();
    int rowsCleared = grid.clearFullRows();
    if(rowsCleared > 0){
        totalRowsCompleted += rowsCleared;
        updateScore(rowsCleared, 0);
        PlaySound(gameRowCompleteSound);
        if(totalRowsCompleted / 5 + 1 > level){
            level++;
            fallInterval *= 0.80;
        }
    }
}

bool game::blockFits(){
    vector<position> tiles = currentBlock.getCellPosition();
    for(position item: tiles){
        if(item.row >= 0 && grid.isCellEmpty(item.row, item.column) == false){
            return false;
        }
    }
    return true;
}

void game::Reset(){
    grid.initialization();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    upcomingBlock = getRandomBlock();
    score = 0;
    level = 1;
    totalRowsCompleted = 0;
    fallInterval = 0.8;
    gameOverSoundPlayed = false;
}

void game::updateScore(int linesCleared, int moveDownPoints){
    score += linesCleared * 100;
    score += moveDownPoints;
}

void game::handlingSounds(){
    if(!gameOver){
        UpdateMusicStream(music);
        gameOverSoundPlayed = false;
    }else if(!gameOverSoundPlayed){
        StopMusicStream(music);
        PlaySound(gameOverSound);
        gameOverSoundPlayed = true;
    }
}