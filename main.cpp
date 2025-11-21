#include "TXLib.h"
#include <iostream>
#include <string>

// Размеры окна
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 600;

// Цвета
const COLORREF BACKGROUND_COLOR = TX_WHITE;
const COLORREF PADDLE_COLOR = TX_BLACK;
const COLORREF BALL_COLOR = TX_RED;
const COLORREF TEXT_COLOR = TX_BLACK;

// Структуры для игровых объектов
struct Paddle {
    int x, y;       // Позиция
    int width, height;
    int speed;
};

struct Ball {
    int x, y;       // Позиция
    int radius;
    int dx, dy;     // Скорость по осям
};

// Глобальные переменные
Paddle paddles[2];  // Массив для двух ракеток
Ball ball;
int score[2] = {0, 0};
bool gameRunning = false;
int menuChoice = 0; // 0 - меню, 1 - игра, 2 - правила, 3 - выход

// Функции
void drawMenu();
void drawRules();
void drawGame();
void drawFinalScene();
void updateGame();
void resetBall();
void playSound(const std::string& soundFile);

int main() {
    txCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT);
    txSetFillColor(BACKGROUND_COLOR);
    txClear();

    // Инициализация ракеток (массив структур)
    paddles[0] = {50, WINDOW_HEIGHT / 2 - 50, 20, 100, 10};      // Левая ракетка
    paddles[1] = {WINDOW_WIDTH - 70, WINDOW_HEIGHT / 2 - 50, 20, 100, 10}; // Правая ракетка

    // Инициализация мяча
    resetBall();

    while (true) {
        txClear();
        txBegin();

        if (menuChoice == 0) {
            drawMenu();
        } else if (menuChoice == 1) {
            if (!gameRunning) {
                score[0] = 0;
                score[1] = 0;
                resetBall();
                gameRunning = true;
            }
            updateGame();
            drawGame();
        } else if (menuChoice == 2) {
            drawRules();
        } else if (menuChoice == 3) {
            break; // Выход
        }

        // Проверка победы
        if (score[0] >= 5 || score[1] >= 5) {
            drawFinalScene();
            gameRunning = false;
        }

        txEnd();
        txSleep(16); // ~60 FPS
    }

    return 0;
}

void drawMenu() {
    txSetColor(TEXT_COLOR);
    txSelectFont("Arial", 50);
    txTextOut(WINDOW_WIDTH / 2 - 150, 100, "Ping Pong Game");

    // Кнопки (простые прямоугольники, клик мышью)
    txRectangle(WINDOW_WIDTH / 2 - 100, 250, WINDOW_WIDTH / 2 + 100, 300);
    txTextOut(WINDOW_WIDTH / 2 - 40, 260, "Старт");

    txRectangle(WINDOW_WIDTH / 2 - 100, 350, WINDOW_WIDTH / 2 + 100, 400);
    txTextOut(WINDOW_WIDTH / 2 - 80, 360, "Правила игры");

    txRectangle(WINDOW_WIDTH / 2 - 100, 450, WINDOW_WIDTH / 2 + 100, 500);
    txTextOut(WINDOW_WIDTH / 2 - 30, 460, "Выход");

    // Обработка клика мыши
    if (txMouseButtons() & 1) { // Левая кнопка
        int mx = txMouseX(), my = txMouseY();
        if (mx >= WINDOW_WIDTH / 2 - 100 && mx <= WINDOW_WIDTH / 2 + 100) {
            if (my >= 250 && my <= 300) menuChoice = 1; // Старт
            else if (my >= 350 && my <= 400) menuChoice = 2; // Правила
            else if (my >= 450 && my <= 500) menuChoice = 3; // Выход
        }
        txSleep(200); // Задержка для предотвращения дребезга
    }
    playSound("menu.wav"); // Фоновая музыка меню (если файл есть)
}

void drawRules() {
    txSetColor(TEXT_COLOR);
    txSelectFont("Arial", 30);
    txTextOut(50, 50, "Правила игры:");
    txTextOut(50, 100, "- Управляйте левой ракеткой: W (вверх), S (вниз)");
    txTextOut(50, 150, "- Управляйте правой ракеткой: Стрелки вверх/вниз");
    txTextOut(50, 200, "- Отбейте мяч, не дайте ему уйти за границу");
    txTextOut(50, 250, "- Первый до 5 очков выигрывает");
    txTextOut(50, 350, "Нажмите ESC для возврата в меню");

    if (GetAsyncKeyState(VK_ESCAPE)) {
        menuChoice = 0;
        txSleep(200);
    }
}

void drawGame() {
    // Рисуем границы поля
    txSetColor(TX_BLACK);
    txRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // Рисуем ракетки (или загружайте изображения из images/)
    txSetFillColor(PADDLE_COLOR);
    txRectangle(paddles[0].x, paddles[0].y, paddles[0].x + paddles[0].width, paddles[0].y + paddles[0].height);
    txRectangle(paddles[1].x, paddles[1].y, paddles[1].x + paddles[1].width, paddles[1].y + paddles[1].height);

    // Рисуем мяч
    txSetFillColor(BALL_COLOR);
    txCircle(ball.x, ball.y, ball.radius);

    // Счет
    txSetColor(TEXT_COLOR);
    txSelectFont("Arial", 40);
    char scoreText[20];  // Буфер для текста счета
    sprintf(scoreText, "%d", score[0]);
    txTextOut(WINDOW_WIDTH / 2 - 50, 20, scoreText);
    sprintf(scoreText, "%d", score[1]);
    txTextOut(WINDOW_WIDTH / 2 + 20, 20, scoreText);
}

void updateGame() {
    // Управление ракетками
    if (GetAsyncKeyState('W') && paddles[0].y > 0) paddles[0].y -= paddles[0].speed;
    if (GetAsyncKeyState('S') && paddles[0].y < WINDOW_HEIGHT - paddles[0].height) paddles[0].y += paddles[0].speed;
    if (GetAsyncKeyState(VK_UP) && paddles[1].y > 0) paddles[1].y -= paddles[1].speed;
    if (GetAsyncKeyState(VK_DOWN) && paddles[1].y < WINDOW_HEIGHT - paddles[1].height) paddles[1].y += paddles[1].speed;

    // Движение мяча
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Отскок от верхней/нижней границы
    if (ball.y <= ball.radius || ball.y >= WINDOW_HEIGHT - ball.radius) {
        ball.dy = -ball.dy;
        playSound("hit.wav");
    }

    // Отскок от ракеток
    for (int i = 0; i < 2; i++) {
        if (ball.x - ball.radius <= paddles[i].x + paddles[i].width &&
            ball.x + ball.radius >= paddles[i].x &&
            ball.y >= paddles[i].y &&
            ball.y <= paddles[i].y + paddles[i].height) {
            ball.dx = -ball.dx;
            playSound("hit.wav");
        }
    }

    // Голы
    if (ball.x < 0) {
        score[1]++;
        resetBall();
        playSound("score.wav");
    } else if (ball.x > WINDOW_WIDTH) {
        score[0]++;
        resetBall();
        playSound("score.wav");
    }

    // Выход в меню по Q
    if (GetAsyncKeyState('Q')) {
        menuChoice = 0;
        gameRunning = false;
        txSleep(200);
    }
}

void drawFinalScene() {
    txSetColor(TEXT_COLOR);
    txSelectFont("Arial", 50);
    std::string winner = (score[0] >= 5) ? "Левый игрок победил!" : "Правый игрок победил!";
    txTextOut(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2 - 50, winner.c_str());
    txTextOut(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2 + 20, "Нажмите ESC для меню");

    if (GetAsyncKeyState(VK_ESCAPE)) {
        menuChoice = 0;
        txSleep(200);
    }
}

void resetBall() {
    ball.x = WINDOW_WIDTH / 2;
    ball.y = WINDOW_HEIGHT / 2;
    ball.radius = 15;
    ball.dx = (rand() % 2 == 0) ? 5 : -5;
    ball.dy = (rand() % 2 == 0) ? 3 : -3;
}

void playSound(const std::string& soundFile) {
    // Простой звук через TXLib (если файл есть в sounds/)
    txPlaySound(soundFile.c_str(), SND_ASYNC);
}

