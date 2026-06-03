#include <raylib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MISTAKES 6 // 최대 틀릴 수 있는 횟수

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "C언어 기초 - 행맨 게임");

    char secretWord[] = "PROGRAMMING";       // 맞춰야 할 정답 단어 (배열)
    int wordLength = strlen(secretWord);   // 단어의 길이
    
    char guessedWord[20]; // 화면에 보여줄 맞춘 글자 상태 (예: _ _ _ _ _ _)
    
    // [for 반복문 활용] - 단어 길이만큼 '_' 문자로 배열 초기화
    for (int i = 0; i < wordLength; i++) {
        guessedWord[i] = '_';
    }
    guessedWord[wordLength] = '\0'; // C언어에서 문자열의 끝을 의미하는 널 문자

    int mistakes = 0;      // 틀린 횟수
    bool gameOver = false; // 게임 오버 상태
    bool gameWon = false;  // 게임 승리 상태

    SetTargetFPS(60); // 게임 속도를 60프레임으로 고정

    // ----------------------------------------------------
    // 2. 메인 게임 루프 [while 반복문 활용]
    // ----------------------------------------------------
    while (!WindowShouldClose()) // 창의 X 버튼을 누를 때까지 무한 반복
    {
        // --- A. 로직 업데이트 (데이터 처리) ---
        
        // [if 조건문 활용] - 게임이 아직 끝나지 않았을 때만 키보드 입력을 받음
        if (!gameOver && !gameWon) {
            int key = GetCharPressed(); // 사용자가 누른 키보드 값을 가져옴

            // 여러 키가 동시에 눌렸을 수 있으므로 버퍼를 비우기 위해 while 사용
            while (key > 0) {
                // 알파벳 a~z 또는 A~Z가 눌렸는지 확인
                if ((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z')) {
                    char guess = toupper((char)key); // 무조건 대문자로 변환해서 비교
                    bool isCorrect = false;

                    // [for문과 if문 중첩 활용] - 입력한 알파벳이 정답 단어에 포함되어 있는지 검사
                    for (int i = 0; i < wordLength; i++) {
                        if (secretWord[i] == guess) {
                            guessedWord[i] = guess; // 맞췄다면 '_'를 알파벳으로 바꿈
                            isCorrect = true;
                        }
                    }

                    // 입력한 글자가 단어에 없다면 틀린 횟수 1 증가
                    if (!isCorrect) {
                        mistakes++;
                    }

                    // 패배 조건: 최대 실수 횟수에 도달했는가?
                    if (mistakes >= MAX_MISTAKES) {
                        gameOver = true;
                    }
                    
                    // 승리 조건: 남은 '_' 가 없고 정답과 완벽히 일치하는가?
                    if (strcmp(secretWord, guessedWord) == 0) {
                        gameWon = true;
                    }
                }
                key = GetCharPressed(); // 다음 입력된 키 확인
            }
        }

        // --- B. 화면 그리기 (렌더링) ---
        BeginDrawing();
        ClearBackground(RAYWHITE); // 배경을 흰색으로 지우기

        DrawText("Hangman Game", 20, 20, 40, DARKGRAY);
        DrawText(TextFormat("Mistakes: %d / %d", mistakes, MAX_MISTAKES), 20, 80, 20, RED);

        DrawLine(500, 500, 700, 500, BLACK); // 바닥
        DrawLine(600, 500, 600, 150, BLACK); // 세로 기둥
        DrawLine(600, 150, 450, 150, BLACK); // 가로 윗 기둥
        DrawLine(450, 150, 450, 200, BLACK); // 밧줄

        if (mistakes >= 1) DrawCircleLines(450, 230, 30, BLACK); // 머리
        if (mistakes >= 2) DrawLine(450, 260, 450, 380, BLACK); // 몸통
        if (mistakes >= 3) DrawLine(450, 300, 400, 350, BLACK); // 왼팔
        if (mistakes >= 4) DrawLine(450, 300, 500, 350, BLACK); // 오른팔
        if (mistakes >= 5) DrawLine(450, 380, 400, 450, BLACK); // 왼다리
        if (mistakes >= 6) DrawLine(450, 380, 500, 450, BLACK); // 오른다리

        DrawText(guessedWord, 50, 400, 50, BLUE);

        if (gameWon) {
            DrawText("YOU WIN!", 250, 250, 60, GREEN);
        } else if (gameOver) {
            DrawText("GAME OVER!", 220, 250, 60, RED);
            DrawText(TextFormat("The word was: %s", secretWord), 200, 320, 30, DARKGRAY);
        }

        EndDrawing();
    }

    // 3. 프로그램 종료 시 메모리 정리
    CloseWindow();
    return 0;
}
