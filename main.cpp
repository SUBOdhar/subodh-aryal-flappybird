#include "raylib.h"
#include <fstream>
#include <string>

struct Pipe {
    float x;
    float height;
    bool passed;
};

struct HighScoreData {
    std::string name = "None";
    int score = 0;
};

HighScoreData LoadHighScore() {
    HighScoreData data;
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        file >> data.name >> data.score;
        file.close();
    }
    return data;
}

void SaveHighScore(const std::string& name, int score) {
    std::ofstream file("highscore.txt");
    if (file.is_open()) {
        file << name << " " << score;
        file.close();
    }
}

int main() {
    InitWindow(800, 600, "Flappy Bird ");
    SetTargetFPS(60);


    HighScoreData highScore = LoadHighScore();
    int score = 0;
    bool gameOver = false;
    bool isNewHighScore = false;
    std::string playerName = "";

    // --- BIRD ---
    float o1X = 200;
    float o2Y = 20;
    float vel = 0;
    float g = 0.5f;


    const int NUM_PIPES = 3;
    Pipe pipes[NUM_PIPES];
    float pipeWidth = 50;
    float pipeSpeed = 3;
    float gapSize = 150;
    float pipeSpacing = 300;

    auto InitPipes = [&]() {
        for (int i = 0; i < NUM_PIPES; i++) {
            pipes[i].x = 800 + (i * pipeSpacing);
            pipes[i].height = GetRandomValue(100, 350);
            pipes[i].passed = false;
        }
    };

    InitPipes();

    while (!WindowShouldClose()) {

        if (!gameOver) {

            if (IsKeyPressed(KEY_SPACE)) {
                vel = -8;
            }


            vel += g;
            o2Y += vel;

            if (o2Y >= 600 - 20) {
                o2Y = 600 - 20;
                vel = 0;
                gameOver = true;
            }

            Vector2 birdPos = { o1X, o2Y };


            for (int i = 0; i < NUM_PIPES; i++) {
                pipes[i].x -= pipeSpeed;

                if (!pipes[i].passed && birdPos.x > pipes[i].x + pipeWidth) {
                    score++;
                    pipes[i].passed = true;
                }

                if (pipes[i].x < -pipeWidth) {
                    pipes[i].x += NUM_PIPES * pipeSpacing;
                    pipes[i].height = GetRandomValue(100, 350);
                    pipes[i].passed = false;
                }

                Rectangle topPipe = { pipes[i].x, 0, pipeWidth, pipes[i].height };
                Rectangle bottomPipe = { pipes[i].x, pipes[i].height + gapSize, pipeWidth, 600 - (pipes[i].height + gapSize) };

                if (CheckCollisionCircleRec(birdPos, 20, topPipe) ||
                    CheckCollisionCircleRec(birdPos, 20, bottomPipe)) {
                    gameOver = true;
                }
            }


            if (gameOver) {
                if (score > highScore.score) {
                    isNewHighScore = true;
                    playerName = "";
                }
            }

        } else if (isNewHighScore) {

            int key = GetCharPressed();
            while (key > 0) {
                if ((key >= 33) && (key <= 125) && (playerName.length() < 12)) {
                    playerName += (char)key;
                }
                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty()) {
                playerName.pop_back();
            }

            if (IsKeyPressed(KEY_ENTER) && !playerName.empty()) {
                highScore.score = score;
                highScore.name = playerName;
                SaveHighScore(highScore.name, highScore.score);
                isNewHighScore = false;
            }

        } else {
            if (IsKeyPressed(KEY_SPACE)) {
                o2Y = 20;
                vel = 0;
                score = 0;
                InitPipes();
                gameOver = false;
            }
        }

        // 4. DRAWING
        BeginDrawing();
            ClearBackground(BLACK);

            if (!gameOver) {
                DrawCircle(o1X, o2Y, 20, RED);

                for (int i = 0; i < NUM_PIPES; i++) {
                    DrawRectangle(pipes[i].x, 0, pipeWidth, pipes[i].height, GREEN);
                    DrawRectangle(pipes[i].x, pipes[i].height + gapSize, pipeWidth, 600 - (pipes[i].height + gapSize), GREEN);
                }

                DrawText(TextFormat("Score: %i", score), 20, 20, 20, WHITE);
                DrawText(TextFormat("Record: %s (%i)", highScore.name.c_str(), highScore.score), 500, 20, 20, YELLOW);

            } else if (isNewHighScore) {
                // Name Entry Overlay
                DrawText("NEW HIGH SCORE!", 230, 180, 40, GOLD);
                DrawText(TextFormat("Score: %i", score), 340, 240, 30, WHITE);

                DrawText("Type Your Name:", 280, 310, 20, LIGHTGRAY);
                DrawRectangle(260, 350, 280, 50, DARKGRAY);
                DrawRectangleLines(260, 350, 280, 50, WHITE);

                DrawText(playerName.c_str(), 280, 362, 28, YELLOW);
                DrawText("Press ENTER to Save", 280, 420, 20, GRAY);

            } else {
                // Regular Game Over Screen
                DrawText("GAME OVER", 280, 200, 40, RED);
                DrawText(TextFormat("Score: %i", score), 340, 260, 25, WHITE);
                DrawText(TextFormat("High Score: %s - %i", highScore.name.c_str(), highScore.score), 260, 300, 25, YELLOW);
                DrawText("Press SPACE to Restart", 260, 380, 20, GRAY);
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
