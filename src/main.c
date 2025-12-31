#include "raylib.h"
#include <math.h>

void Movement(Vector2 *player, float currentSpeed);
void RandomDoor(Rectangle *door);

int main(void)
{
    int screenWidth = 800;
    int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Doors but in C");
    InitAudioDevice();

    Rectangle door = {200, 100, 60, 100};

    float playerSize = 40;
    Vector2 playerPos = {400, 500};

    float speed = 150.0f;
    float stamina = 100.0f;

    float staminaDrain = 50.0f;
    float staminaRegen = 20.0f;

    bool isTired = false;

    Rectangle staminaBar = {10, screenHeight - 30, screenWidth - 20, 20};

    int currentRoom = 0;

    Vector2 monsterPos = {100, 100};
    float monsterSpeed = 120.0f;
    float monsterSize = 40;
    bool monsterActive = false;

    Sound effect1 = LoadSound("resources/ef1.mp3");
    Sound effect2 = LoadSound("resources/ef2.mp3");

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        float currentSpeed = speed * dt;
        Vector2 oldPos = playerPos;

        bool isRunning = IsKeyDown(KEY_LEFT_SHIFT) && stamina > 0;

        if (isRunning && !isTired)
        {
            currentSpeed *= 2.0f;
            stamina -= staminaDrain * dt;
        }
        else
        {
            stamina += staminaRegen * dt;
        }

        if (stamina < 0)
        {
            isTired = true;
            stamina = 0;
        }

        if (stamina > 100.0f)
        {
            stamina = 100.0f;
            isTired = false;
        }

        Movement(&playerPos, currentSpeed);

        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("WASD to Move", 10, 10, 20, WHITE);

        DrawRectangleRec(door, BROWN);
        DrawText(TextFormat("%d", currentRoom), door.x, door.y, 16, WHITE);

        Rectangle playerRect = {playerPos.x, playerPos.y, playerSize, playerSize};
        DrawRectangleRec(playerRect, BLUE);

        float ratio = (stamina / 100.0f);

        DrawRectangle(staminaBar.x, staminaBar.y, staminaBar.width * ratio, staminaBar.height, GREEN);

        if (monsterActive)
        {
            Vector2 direction;

            direction.x = playerPos.x - monsterPos.x;
            direction.y = playerPos.y - monsterPos.y;

            float length = sqrtf(direction.x * direction.x + direction.y * direction.y);

            if (length != 0)
            {
                direction.x /= length;
                direction.y /= length;
            }

            monsterPos.x += direction.x * monsterSpeed * dt;
            monsterPos.y += direction.y * monsterSpeed * dt;

            Rectangle monsterRect = {
                monsterPos.x,
                monsterPos.y,
                monsterSize,
                monsterSize,
            };
            DrawRectangleRec(monsterRect, RED);

            if (CheckCollisionRecs(playerRect, monsterRect))
            {
                DrawText("GAME OVER", 300, 250, 40, RED);
            }
        }

        if (CheckCollisionRecs(playerRect, door))
        {
            if (IsSoundPlaying(effect1))
                StopSound(effect1);

            if (IsSoundPlaying(effect2))
                StopSound(effect2);

            currentRoom++;

            playerPos = (Vector2){door.x, 500};

            RandomDoor(&door);

            monsterActive = (GetRandomValue(0, 100) < 40);

            if (monsterActive)
            {
                monsterPos.x = GetRandomValue(0, 760);
                monsterPos.y = GetRandomValue(0, 400);

                if (GetRandomValue(0, 1) == 1)
                {
                    PlaySound(effect1);
                    SetSoundVolume(effect1, 1.0f);
                }
                else
                {
                    PlaySound(effect2);
                    SetSoundVolume(effect2, 1.0f);
                }
            }
        }

        if (playerPos.x < 0)
            playerPos.x = 0;

        if (playerPos.x > screenWidth - playerSize)
            playerPos.x = screenWidth - playerSize;

        if (playerPos.y < (door.y + door.height))
            playerPos.y = (door.y + door.height);

        if (playerPos.y > screenHeight - playerSize - staminaBar.height - 20)
            playerPos.y = screenHeight - playerSize - staminaBar.height - 20;

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();

    return 0;
}

void Movement(Vector2 *player, float currentSpeed)
{
    if (IsKeyDown(KEY_W))
        player->y -= currentSpeed;
    if (IsKeyDown(KEY_S))
        player->y += currentSpeed;
    if (IsKeyDown(KEY_A))
        player->x -= currentSpeed;
    if (IsKeyDown(KEY_D))
        player->x += currentSpeed;
}

void RandomDoor(Rectangle *door)
{
    door->width = 60;
    door->height = 100;

    door->x = GetRandomValue(50, 800 - 50 - door->width);
    door->y = 50;
}