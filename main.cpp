#include<iostream>
#include<raylib.h>
#include<raymath.h>
#include"setup.h"
#include"colors.h"
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

enum Screen { MENU, GAME, GUIDE, THEMES, GAME_OVER };
Screen currentScreen = MENU;

struct Theme {
    const char* name;
    Color background;
    Color gridBg;
    Color gridLine;
    Color panelBg;
    Color panelBorder;
    Color textPrimary;
    Color textSecondary;
    Color accent;
};

Theme themes[] = {
    {
        "CLASSIC",
        {15, 15, 15, 255},
        {25, 25, 25, 255},
        {40, 40, 40, 255},
        {30, 30, 30, 255},
        {60, 60, 60, 255},
        {240, 240, 240, 255},
        {140, 140, 140, 255},
        {0, 200, 80, 255},
    },
    {
        "OCEAN",
        {8, 20, 40, 255},
        {12, 28, 55, 255},
        {20, 50, 90, 255},
        {15, 35, 65, 255},
        {30, 70, 120, 255},
        {210, 230, 255, 255},
        {100, 150, 210, 255},
        {0, 160, 255, 255},
    },
    {
        "SUNSET",
        {25, 10, 5, 255},
        {35, 15, 8, 255},
        {70, 30, 15, 255},
        {40, 18, 10, 255},
        {100, 45, 20, 255},
        {255, 230, 210, 255},
        {200, 140, 100, 255},
        {255, 100, 30, 255},
    },
    {
        "MINT",
        {5, 20, 15, 255},
        {8, 30, 22, 255},
        {15, 60, 45, 255},
        {10, 35, 26, 255},
        {20, 80, 58, 255},
        {210, 255, 235, 255},
        {100, 200, 155, 255},
        {0, 220, 130, 255},
    },
};

int selectedTheme = 0;
int totalThemes = 4;
Theme& T() { return themes[selectedTheme]; }

struct FallingBlock {
    float x, y, speed;
    int size;
    float alpha;
};

const int FALLING_COUNT = 18;
FallingBlock fallingBlocks[FALLING_COUNT];

void initFallingBlocks(int screenW, int screenH) {
    for(int i = 0; i < FALLING_COUNT; i++) {
        fallingBlocks[i].x = (float)(rand() % screenW);
        fallingBlocks[i].y = (float)(rand() % screenH);
        fallingBlocks[i].speed = 40.0f + (rand() % 80);
        fallingBlocks[i].size = 20 + (rand() % 20);
        fallingBlocks[i].alpha = 0.04f + (rand() % 12) * 0.01f;
    }
}

void updateFallingBlocks(int screenH, int screenW, float dt) {
    for(int i = 0; i < FALLING_COUNT; i++) {
        fallingBlocks[i].y += fallingBlocks[i].speed * dt;
        if(fallingBlocks[i].y > screenH + 40) {
            fallingBlocks[i].y = -40;
            fallingBlocks[i].x = (float)(rand() % screenW);
        }
    }
}

void drawFallingBlocks() {
    for(int i = 0; i < FALLING_COUNT; i++) {
        Color c = T().accent;
        c.a = (unsigned char)(fallingBlocks[i].alpha * 255);
        int s = fallingBlocks[i].size;
        DrawRectangleRounded({fallingBlocks[i].x, fallingBlocks[i].y, (float)s, (float)s}, 0.2f, 4, c);
    }
}

double lastUpdateTime = 0;
bool eventTriggered(double interval) {
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval) {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int menuSelection = 0;
float titlePulse = 0;

void drawPanel(float x, float y, float w, float h) {
    DrawRectangleRounded({x, y, w, h}, 0.12f, 8, T().panelBg);
    DrawRectangleRoundedLines({x, y, w, h}, 0.12f, 8, T().panelBorder);
}

void drawAccentBar(float x, float y, float w, float h) {
    DrawRectangle((int)x, (int)y, (int)w, (int)h, T().accent);
}

void drawMenu(Font& font, int sw, int sh) {
    drawFallingBlocks();

    titlePulse += GetFrameTime() * 2.0f;
    float pulse = 1.0f + sinf(titlePulse) * 0.02f;
    const char* title = "TETRIS";
    float titleSize = 140 * pulse;
    Vector2 titleMeasure = MeasureTextEx(font, title, titleSize, 4);
    float titleX = sw / 2.0f - titleMeasure.x / 2.0f;
    float titleY = sh * 0.12f;

    Color shadowColor = T().accent;
    shadowColor.a = 60;
    DrawTextEx(font, title, {titleX + 6, titleY + 6}, titleSize, 4, shadowColor);
    DrawTextEx(font, title, {titleX, titleY}, titleSize, 4, T().textPrimary);

    drawAccentBar(sw / 2.0f - 200, titleY + titleMeasure.y + 10, 400, 3);

    const char* items[] = {"START GAME", "GUIDE", "CHANGE THEME"};
    float menuY = sh * 0.52f;
    float menuW = 420;
    float menuH = 70;
    float menuX = sw / 2.0f - menuW / 2.0f;

    for(int i = 0; i < 3; i++) {
        float y = menuY + i * (menuH + 16);
        bool selected = (menuSelection == i);

        if(selected) {
            DrawRectangleRounded({menuX, y, menuW, menuH}, 0.2f, 8, T().accent);
            Vector2 m = MeasureTextEx(font, items[i], 36, 2);
            DrawTextEx(font, items[i], {menuX + menuW/2 - m.x/2, y + menuH/2 - m.y/2}, 36, 2, {15,15,15,255});
        } else {
            drawPanel(menuX, y, menuW, menuH);
            Vector2 m = MeasureTextEx(font, items[i], 34, 2);
            DrawTextEx(font, items[i], {menuX + menuW/2 - m.x/2, y + menuH/2 - m.y/2}, 34, 2, T().textSecondary);
        }
    }

    Vector2 hintM = MeasureTextEx(font, "UP / DOWN to navigate    ENTER to select", 22, 2);
    DrawTextEx(font, "UP / DOWN to navigate    ENTER to select",
        {sw/2.0f - hintM.x/2.0f, (float)sh - 60}, 22, 2, T().textSecondary);
}

void drawGuide(Font& font, int sw, int sh) {
    float panelW = 800, panelH = 680;
    float panelX = sw/2.0f - panelW/2.0f;
    float panelY = sh/2.0f - panelH/2.0f;
    drawPanel(panelX, panelY, panelW, panelH);
    drawAccentBar(panelX, panelY, panelW, 4);

    DrawTextEx(font, "GUIDE", {panelX + 40, panelY + 30}, 60, 3, T().accent);

    DrawTextEx(font, "CONTROLS", {panelX + 40, panelY + 120}, 30, 2, T().textPrimary);
    drawAccentBar(panelX + 40, panelY + 158, 340, 2);

    const char* controls[][2] = {
        {"LEFT / RIGHT", "Move piece"},
        {"UP",           "Rotate piece"},
        {"DOWN",         "Soft drop (+1 pt)"},
    };
    for(int i = 0; i < 3; i++) {
        float y = panelY + 175 + i * 52;
        DrawTextEx(font, controls[i][0], {panelX + 40, y}, 26, 2, T().accent);
        DrawTextEx(font, controls[i][1], {panelX + 280, y}, 26, 2, T().textSecondary);
    }

    DrawTextEx(font, "SCORING", {panelX + 40, panelY + 360}, 30, 2, T().textPrimary);
    drawAccentBar(panelX + 40, panelY + 398, 340, 2);
    const char* scoring[][2] = {
        {"1 line",    "100 pts"},
        {"Soft drop", "1 pt per cell"},
    };
    for(int i = 0; i < 2; i++) {
        float y = panelY + 415 + i * 52;
        DrawTextEx(font, scoring[i][0], {panelX + 40, y}, 26, 2, T().accent);
        DrawTextEx(font, scoring[i][1], {panelX + 280, y}, 26, 2, T().textSecondary);
    }

    DrawTextEx(font, "LEVELS", {panelX + 480, panelY + 120}, 30, 2, T().textPrimary);
    drawAccentBar(panelX + 480, panelY + 158, 280, 2);
    DrawTextEx(font, "Every 5 lines = +1 level", {panelX + 480, panelY + 175}, 22, 2, T().textSecondary);
    DrawTextEx(font, "Speed increases 20%",      {panelX + 480, panelY + 210}, 22, 2, T().textSecondary);
    DrawTextEx(font, "per level up",             {panelX + 480, panelY + 245}, 22, 2, T().textSecondary);
    DrawTextEx(font, "Max level: 5+",            {panelX + 480, panelY + 295}, 22, 2, T().textSecondary);

    float btnW = 260, btnH = 60;
    DrawRectangleRounded({panelX + panelW/2 - btnW/2, panelY + panelH - 90, btnW, btnH}, 0.2f, 8, T().accent);
    Vector2 bm = MeasureTextEx(font, "BACK", 32, 2);
    DrawTextEx(font, "BACK", {panelX + panelW/2 - bm.x/2, panelY + panelH - 90 + btnH/2 - bm.y/2}, 32, 2, {15,15,15,255});
}

int themeHover = 0;
void drawThemes(Font& font, int sw, int sh) {
    float panelW = 900, panelH = 600;
    float panelX = sw/2.0f - panelW/2.0f;
    float panelY = sh/2.0f - panelH/2.0f;
    drawPanel(panelX, panelY, panelW, panelH);
    drawAccentBar(panelX, panelY, panelW, 4);

    DrawTextEx(font, "THEMES", {panelX + 40, panelY + 30}, 60, 3, T().accent);

    float cardW = 180, cardH = 260;
    float startX = panelX + (panelW - (cardW * 4 + 30 * 3)) / 2.0f;
    float cardY = panelY + 130;

    for(int i = 0; i < totalThemes; i++) {
        float cx = startX + i * (cardW + 30);
        bool isSelected = (selectedTheme == i);
        bool isHover = (themeHover == i);

        Color border = (isSelected || isHover) ? themes[i].accent : themes[i].panelBorder;
        DrawRectangleRounded({cx, cardY, cardW, cardH}, 0.1f, 8, themes[i].background);
        DrawRectangleRoundedLines({cx, cardY, cardW, cardH}, 0.1f, 8, border);
        if(isSelected) drawAccentBar(cx, cardY, cardW, 4);

        DrawRectangleRounded({cx + 15, cardY + 20, cardW - 30, 120}, 0.05f, 4, themes[i].gridBg);
        Color a = themes[i].accent;
        DrawRectangle((int)cx + 20, (int)cardY + 100, 22, 22, a);
        DrawRectangle((int)cx + 44, (int)cardY + 100, 22, 22, a);
        DrawRectangle((int)cx + 44, (int)cardY + 76,  22, 22, a);
        DrawRectangle((int)cx + 68, (int)cardY + 76,  22, 22, a);

        Vector2 nm = MeasureTextEx(font, themes[i].name, 26, 2);
        DrawTextEx(font, themes[i].name, {cx + cardW/2 - nm.x/2, cardY + 155}, 26, 2, themes[i].textPrimary);

        if(isSelected) {
            Vector2 sm = MeasureTextEx(font, "ACTIVE", 20, 2);
            DrawTextEx(font, "ACTIVE", {cx + cardW/2 - sm.x/2, cardY + 195}, 20, 2, themes[i].accent);
        }
    }

    float btnW = 260, btnH = 60;
    DrawRectangleRounded({panelX + panelW/2 - btnW/2, panelY + panelH - 90, btnW, btnH}, 0.2f, 8, T().accent);
    Vector2 bm = MeasureTextEx(font, "BACK", 32, 2);
    DrawTextEx(font, "BACK", {panelX + panelW/2 - bm.x/2, panelY + panelH - 90 + btnH/2 - bm.y/2}, 32, 2, {15,15,15,255});

    DrawTextEx(font, "LEFT / RIGHT to browse    ENTER to select    ESC to go back",
        {panelX + 40, panelY + panelH - 30}, 20, 2, T().textSecondary);
}

float gameOverPulse = 0;
void drawGameOver(Font& font, int sw, int sh, int finalScore) {
    DrawRectangle(0, 0, sw, sh, {0, 0, 0, 160});

    float panelW = 500, panelH = 400;
    float panelX = sw/2.0f - panelW/2.0f;
    float panelY = sh/2.0f - panelH/2.0f;
    drawPanel(panelX, panelY, panelW, panelH);
    drawAccentBar(panelX, panelY, panelW, 4);

    gameOverPulse += GetFrameTime() * 3.0f;
    float pulse = 1.0f + sinf(gameOverPulse) * 0.04f;
    float goSize = 64 * pulse;
    Vector2 gm = MeasureTextEx(font, "GAME OVER", goSize, 3);
    DrawTextEx(font, "GAME OVER", {panelX + panelW/2 - gm.x/2, panelY + 40}, goSize, 3, T().accent);

    DrawTextEx(font, "SCORE", {panelX + 40, panelY + 160}, 28, 2, T().textSecondary);
    char scoreStr[20];
    sprintf(scoreStr, "%d", finalScore);
    DrawTextEx(font, scoreStr, {panelX + 40, panelY + 200}, 72, 2, T().textPrimary);

    float btnW = 320, btnH = 60;
    DrawRectangleRounded({panelX + panelW/2 - btnW/2, panelY + panelH - 90, btnW, btnH}, 0.2f, 8, T().accent);
    Vector2 bm = MeasureTextEx(font, "MAIN MENU", 32, 2);
    DrawTextEx(font, "MAIN MENU", {panelX + panelW/2 - bm.x/2, panelY + panelH - 90 + btnH/2 - bm.y/2}, 32, 2, {15,15,15,255});
}

void drawGameUI(Font& font, game& g, int sw, int sh) {
    int gridPixelW = 300;
    int gridPixelH = 600;
    int gridX = sw/2 - gridPixelW/2 - 100;
    int gridY = sh/2 - gridPixelH/2;

    g.grid.offsetX = gridX;
    g.grid.offsetY = gridY;

    DrawRectangle(gridX - 2, gridY - 2, gridPixelW + 4, gridPixelH + 4, T().panelBorder);
    DrawRectangle(gridX, gridY, gridPixelW, gridPixelH, T().gridBg);

    for(int r = 1; r < 20; r++)
        DrawLine(gridX, gridY + r*30, gridX + gridPixelW, gridY + r*30, T().gridLine);
    for(int c = 1; c < 10; c++)
        DrawLine(gridX + c*30, gridY, gridX + c*30, gridY + gridPixelH, T().gridLine);

    int panelX = gridX + gridPixelW + 40;
    int panelW = 220;

    drawPanel(panelX, gridY, panelW, 100);
    DrawTextEx(font, "SCORE", {(float)panelX + 16, (float)gridY + 10}, 26, 2, T().textSecondary);
    drawAccentBar(panelX, gridY + 42, panelW, 2);
    char scoreStr[20]; sprintf(scoreStr, "%d", g.score);
    DrawTextEx(font, scoreStr, {(float)panelX + 16, (float)gridY + 52}, 38, 2, T().textPrimary);

    drawPanel(panelX, gridY + 116, panelW, 100);
    DrawTextEx(font, "LEVEL", {(float)panelX + 16, (float)gridY + 126}, 26, 2, T().textSecondary);
    drawAccentBar(panelX, gridY + 158, panelW, 2);
    char levelStr[10]; sprintf(levelStr, "%d", g.getLevel());
    DrawTextEx(font, levelStr, {(float)panelX + 16, (float)gridY + 168}, 38, 2, T().textPrimary);

    drawPanel(panelX, gridY + 232, panelW, 100);
    DrawTextEx(font, "LINES", {(float)panelX + 16, (float)gridY + 242}, 26, 2, T().textSecondary);
    drawAccentBar(panelX, gridY + 274, panelW, 2);
    char linesStr[10]; sprintf(linesStr, "%d", g.getTotalRows());
    DrawTextEx(font, linesStr, {(float)panelX + 16, (float)gridY + 284}, 38, 2, T().textPrimary);

    drawPanel(panelX, gridY + 348, panelW, 200);
    DrawTextEx(font, "NEXT", {(float)panelX + 16, (float)gridY + 358}, 26, 2, T().textSecondary);
    drawAccentBar(panelX, gridY + 390, panelW, 2);

    g.draw(gridX, gridY, panelX, gridY + 400);
}

void handleMenuInput() {
    if(IsKeyPressed(KEY_DOWN))  menuSelection = (menuSelection + 1) % 3;
    if(IsKeyPressed(KEY_UP))    menuSelection = (menuSelection + 2) % 3;
    if(IsKeyPressed(KEY_ENTER)) {
        if(menuSelection == 0) currentScreen = GAME;
        if(menuSelection == 1) currentScreen = GUIDE;
        if(menuSelection == 2) currentScreen = THEMES;
    }
}

void handleGuideInput() {
    if(IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_BACKSPACE))
        currentScreen = MENU;
}

void handleThemeInput() {
    if(IsKeyPressed(KEY_RIGHT)) themeHover = (themeHover + 1) % totalThemes;
    if(IsKeyPressed(KEY_LEFT))  themeHover = (themeHover + totalThemes - 1) % totalThemes;
    if(IsKeyPressed(KEY_ENTER)) selectedTheme = themeHover;
    if(IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) currentScreen = MENU;
}

int main() {
    srand(time(0));

    const int SW = 1280;
    const int SH = 900;

    InitWindow(SW, SH, "Tetris");
    SetTargetFPS(60);

    Font font = LoadFontEx("Debrosee-ALPnL.ttf", 128, 0, 0);
    initFallingBlocks(SW, SH);

    game* g = new game();

    while(!WindowShouldClose()) {
        float dt = GetFrameTime();
        updateFallingBlocks(SH, SW, dt);

        if(currentScreen == MENU)        handleMenuInput();
        else if(currentScreen == GUIDE)  handleGuideInput();
        else if(currentScreen == THEMES) handleThemeInput();
        else if(currentScreen == GAME) {
            g->userInput();
            g->handlingSounds();
            UpdateMusicStream(g->music);
            if(eventTriggered(g->getFallInterval())) g->moveDown();
            if(g->gameOver) currentScreen = GAME_OVER;
        }
        else if(currentScreen == GAME_OVER) {
            if(IsKeyPressed(KEY_ENTER)) {
                delete g;
                g = new game();
                currentScreen = MENU;
            }
        }

        BeginDrawing();
        ClearBackground(T().background);

        if(currentScreen == MENU)        drawMenu(font, SW, SH);
        else if(currentScreen == GUIDE)  drawGuide(font, SW, SH);
        else if(currentScreen == THEMES) drawThemes(font, SW, SH);
        else if(currentScreen == GAME)   drawGameUI(font, *g, SW, SH);
        else if(currentScreen == GAME_OVER) {
            drawGameUI(font, *g, SW, SH);
            drawGameOver(font, SW, SH, g->score);
        }

        EndDrawing();
    }

    delete g;
    UnloadFont(font);
    CloseWindow();
    return 0;
}