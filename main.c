#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "raylib.h"

#define G 20.0f
#define PLAYER_BASE_SPEED 200.0f
#define PLAYER_JUMP_FORCE 500.0f
#define PLAYER_WIDTH 40.0f
#define PLAYER_HEIGHT 40.0f
#define TOP_LEFT 0
#define TOP_RIGHT 1
#define BOTTOM_LEFT 2
#define BOTTOM_RIGHT 3


typedef struct Player {
    Vector2 position;
    Vector2 velocity;
    bool canJump;
} Player;

typedef struct Platform {
    Rectangle rect;
    Color color;
} Platform;


void UpdatePlayer(Player *player, Platform *platforms, int platformsLength, float delta);
bool CheckCollision(Rectangle rect1, Rectangle rect2);
bool IsPointInRect(Vector2 point, Rectangle rect);
void GetRectCorners(Vector2* corners, Rectangle rect);
void ResolveCollision(Player* player, Rectangle rect, Vector2* playerCorners, bool* collidedCorners);


int main(void) {
    InitWindow(800, 600, "Test window");
    SetTargetFPS(60);

    float deltaTime = 0;
    char framesPerSecond[10];


    Player player = { 0 };
    player.position = (Vector2){ 400, 280 };
    player.velocity = (Vector2){ 0, 0 };
    player.canJump = false;

    Platform platforms[] = {
        {{ 0, 400, 1000, 200 }, GRAY },
        {{ 300, 200, 400, 10 }, GRAY },
        {{ 250, 300, 100, 10 }, GRAY },
        {{ 650, 300, 100, 10 }, GRAY },
        {{ 0, 0, 50, 1000 }, GRAY },
        {{ 750, 0, 50, 1000 }, GRAY }
    };

    int platformsLength = sizeof(platforms)/sizeof(platforms[0]);

    while (!WindowShouldClose()) {
        // update
        deltaTime = GetFrameTime();
        snprintf(framesPerSecond, sizeof(framesPerSecond), "%.2f", 1.0f / deltaTime);

        UpdatePlayer(&player, platforms, platformsLength, deltaTime);
        
        // DRAW 
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i = 0; i < platformsLength; i++) DrawRectangleRec(platforms[i].rect, platforms[i].color);

        Rectangle playerRect = { player.position.x, player.position.y, 40.0f, 40.0f };
        DrawRectangleRec(playerRect, RED);

        // FPS 
        char FPStext[14] = "FPS: ";
        strcat(FPStext, framesPerSecond);
        DrawText(FPStext, 10, 10, 20, DARKGRAY);

        // END
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


void UpdatePlayer(Player *player, Platform *platforms, int platformsLength, float delta) {
    player->position.x += player->velocity.x*delta;
    player->position.y += player->velocity.y*delta;

    player->velocity.x = 0;
    bool startJump = false;

    if (IsKeyDown(KEY_RIGHT)) player->velocity.x += PLAYER_BASE_SPEED;
    if (IsKeyDown(KEY_LEFT)) player->velocity.x -= PLAYER_BASE_SPEED;
    if (IsKeyPressed(KEY_UP) && player->canJump) {
        player->velocity.y = -PLAYER_JUMP_FORCE;
        player->canJump = false;
        startJump = true;
    }

    bool isGrounded = false;
    bool hasCollided = false;

    Vector2* corners = malloc(4 * sizeof(Vector2));
    Rectangle playerRect = { player->position.x, player->position.y, PLAYER_WIDTH, PLAYER_HEIGHT };
    GetRectCorners(corners, playerRect);
    
    bool* collidedCorners = malloc(4 * sizeof(bool));
    for (int i = 0; i < 4; i++) collidedCorners[i] = false;

    for (int i = 0; i < platformsLength; i++) { 
        Rectangle platformRect = (platforms + i)->rect;
        if (CheckCollision(playerRect, platformRect)) {
            hasCollided = true;
            for (int i = 0; i < 4; i++) {
                if (IsPointInRect(corners[i], platformRect)) {
                    collidedCorners[i] = true;
                }
            }
            ResolveCollision(player, platformRect, corners, collidedCorners);
            break;
        }
    } 

    printf("Bottom Left: %b, ", collidedCorners[BOTTOM_LEFT]);
    printf("Bottom Right: %b, ", collidedCorners[BOTTOM_RIGHT]);
    printf("Top Left: %b, ", collidedCorners[TOP_LEFT]);
    printf("Top Right: %b\n", collidedCorners[TOP_RIGHT]);
    
    if (collidedCorners[BOTTOM_LEFT] || collidedCorners[BOTTOM_RIGHT]) isGrounded = true;

    if (isGrounded) {
        player->canJump = true;
        if (!startJump) player->velocity.y = 0.0f;
    } else {
        player->velocity.y += G;
    }

    free(corners);
    free(collidedCorners);
}

bool CheckCollision(Rectangle rect1, Rectangle rect2) {
    return (rect1.x < rect2.x + rect2.width && 
        rect1.x + rect1.width > rect2.x &&
        rect1.y < rect2.y + rect2.height &&
        rect1.y + rect1.height > rect2.y);
}

bool IsPointInRect(Vector2 point, Rectangle rect) {
    return (rect.x < point.x &&
            rect.x + rect.width > point.x &&
            rect.y < point.y && 
            rect.y + rect.height > point.y);
}

void GetRectCorners(Vector2* corners, Rectangle rect) {
    corners[TOP_LEFT] = (Vector2){ rect.x, rect.y };
    corners[TOP_RIGHT] = (Vector2){ rect.x + rect.width, rect.y };
    corners[BOTTOM_LEFT] = (Vector2){ rect.x, rect.y + rect.height};
    corners[BOTTOM_RIGHT] = (Vector2){ rect.x + rect.width, rect.y + rect.height};
}

void ResolveCollision(Player* player, Rectangle rect, Vector2* playerCorners, bool* collidedCorners) {
    if(collidedCorners[BOTTOM_LEFT] && collidedCorners[BOTTOM_RIGHT]) {
        float difference = playerCorners[BOTTOM_RIGHT].y - rect.y;
        player->position.y -= difference;
    }
    if(collidedCorners[TOP_LEFT] && collidedCorners[TOP_RIGHT]) {
        player->velocity.y = 0;
    }
    if(collidedCorners[BOTTOM_RIGHT] && collidedCorners[TOP_RIGHT]) {
        float difference = playerCorners[BOTTOM_RIGHT].x - rect.x;
        player->position.x -= difference;
    }
    if(collidedCorners[BOTTOM_LEFT] && collidedCorners[TOP_LEFT]) {
        float difference = playerCorners[BOTTOM_LEFT].x - rect.x - rect.width;
        player->position.x -= difference;
    }

}
