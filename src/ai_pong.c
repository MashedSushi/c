#include "raylib.h"
#include <stdbool.h>

enum { WIDTH = 960, HEIGHT = 600, TOP = 114, BOTTOM = 534, WIN_SCORE = 5 };
static const float BALL_RADIUS = 9;
static const Color BACKGROUND = {14, 21, 28, 255};
static const Color COURT = {19, 36, 43, 255};
static const Color LINE = {50, 76, 81, 255};
static const Color MINT = {93, 232, 193, 255};
static const Color CORAL = {255, 151, 116, 255};
static const Color DIM = {153, 176, 184, 255};

typedef struct {
    Rectangle player, ai;
    Vector2 ball, velocity;
    int playerScore, aiScore, rally, serveDirection;
    bool inPlay;
} Match;

static float Clamp(float value, float low, float high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static void ResetBall(Match *match, int direction)
{
    match->ball = (Vector2){WIDTH / 2.0f, (TOP + BOTTOM) / 2.0f};
    match->velocity = (Vector2){0, 0};
    match->serveDirection = direction;
    match->rally = 0;
    match->inPlay = false;
}

static Match NewMatch(void)
{
    Match match = {
        .player = {53, (TOP + BOTTOM - 102) / 2.0f, 15, 102},
        .ai = {892, (TOP + BOTTOM - 102) / 2.0f, 15, 102}
    };
    ResetBall(&match, 1);
    return match;
}

static void Bounce(Match *match, Rectangle paddle, int direction)
{
    float offset = (match->ball.y - (paddle.y + paddle.height / 2)) / (paddle.height / 2);
    match->velocity.x = direction * Clamp(420 + match->rally * 25, 420, 720);
    match->velocity.y = Clamp(offset, -1, 1) * 355;
    match->ball.x = direction > 0 ? paddle.x + paddle.width + BALL_RADIUS : paddle.x - BALL_RADIUS;
    match->rally++;
}

static void UpdateMatch(Match *match, float dt)
{
    if (IsKeyPressed(KEY_R)) *match = NewMatch();
    if (match->playerScore >= WIN_SCORE || match->aiScore >= WIN_SCORE) return;

    int move = (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) -
               (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W));
    match->player.y = Clamp(match->player.y + move * 520 * dt, TOP, BOTTOM - match->player.height);

    if (!match->inPlay) {
        if (IsKeyPressed(KEY_SPACE)) {
            match->velocity = (Vector2){match->serveDirection * 420, GetRandomValue(0, 1) ? 135 : -135};
            match->inPlay = true;
        }
        return;
    }

    // The AI follows the ball as it approaches and returns to center otherwise.
    float target = match->velocity.x > 0 ? match->ball.y : (TOP + BOTTOM) / 2.0f;
    float difference = target - (match->ai.y + match->ai.height / 2);
    match->ai.y = Clamp(match->ai.y + Clamp(difference, -295 * dt, 295 * dt), TOP, BOTTOM - match->ai.height);

    // Short steps prevent a fast ball from skipping over a paddle.
    for (int step = 0; step < 4; step++) {
        match->ball.x += match->velocity.x * dt / 4;
        match->ball.y += match->velocity.y * dt / 4;
        if (match->ball.y < TOP + BALL_RADIUS || match->ball.y > BOTTOM - BALL_RADIUS) {
            match->ball.y = Clamp(match->ball.y, TOP + BALL_RADIUS, BOTTOM - BALL_RADIUS);
            match->velocity.y = -match->velocity.y;
        }
        if (match->velocity.x < 0 && CheckCollisionCircleRec(match->ball, BALL_RADIUS, match->player))
            Bounce(match, match->player, 1);
        if (match->velocity.x > 0 && CheckCollisionCircleRec(match->ball, BALL_RADIUS, match->ai))
            Bounce(match, match->ai, -1);
        if (match->ball.x < -BALL_RADIUS) {
            match->aiScore++;
            ResetBall(match, 1);
            break;
        }
        if (match->ball.x > WIDTH + BALL_RADIUS) {
            match->playerScore++;
            ResetBall(match, -1);
            break;
        }
    }
}

static void DrawCentered(const char *text, int y, int size, Color color)
{
    DrawText(text, (WIDTH - MeasureText(text, size)) / 2, y, size, color);
}

static void DrawMatch(const Match *match)
{
    ClearBackground(BACKGROUND);
    DrawText("AI PONG", 30, 31, 34, RAYWHITE);
    DrawText("FIRST TO 5", 33, 75, 15, DIM);
    DrawText(TextFormat("YOU  %d", match->playerScore), 305, 45, 28, MINT);
    DrawText(TextFormat("%d  CPU", match->aiScore), 541, 45, 28, CORAL);
    DrawRectangle(30, TOP, WIDTH - 60, BOTTOM - TOP, COURT);
    DrawRectangleLines(30, TOP, WIDTH - 60, BOTTOM - TOP, LINE);
    for (int y = TOP + 14; y < BOTTOM - 14; y += 26)
        DrawRectangle(WIDTH / 2 - 1, y, 2, 12, LINE);
    DrawCircleLines(WIDTH / 2, (TOP + BOTTOM) / 2, 72, LINE);

    DrawRectangleRounded(match->player, 0.8f, 8, MINT);
    DrawRectangleRounded(match->ai, 0.8f, 8, CORAL);
    DrawCircleV(match->ball, BALL_RADIUS, RAYWHITE);

    if (!match->inPlay) {
        if (match->playerScore == WIN_SCORE || match->aiScore == WIN_SCORE) {
            DrawCentered(match->playerScore == WIN_SCORE ? "YOU WIN" : "CPU WINS", 230, 36, RAYWHITE);
            DrawCentered("Press R for a new match", 374, 20, DIM);
        } else {
            DrawCentered("Press SPACE to serve", 374, 20, RAYWHITE);
        }
    }
    DrawText("W / S or UP / DOWN   Move", 31, 559, 18, DIM);
    DrawText(TextFormat("Rally  %d", match->rally), 421, 559, 18, DIM);
    DrawText("R   Restart     ESC   Exit", 692, 559, 18, DIM);
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "AI Pong - C and raylib");
    if (!IsWindowReady()) return 1;
    SetTargetFPS(60);
    Match match = NewMatch();
    while (!WindowShouldClose()) {
        UpdateMatch(&match, Clamp(GetFrameTime(), 0, 0.05f));
        BeginDrawing();
        DrawMatch(&match);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
