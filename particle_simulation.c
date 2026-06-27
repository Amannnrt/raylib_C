#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define MAX_BALLS 9000

#define BALL_RADIUS 3
#define BALL_DIAMETER (BALL_RADIUS * 2.0)

#define GRAVITY 800.0
#define WALL_RESTITUTION 0.4
#define BALL_RESTITUTION 0.8

#define MIN_BOUNCE_SPEED 5.0

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Ball;

void checkWallCollision(Ball *ball)
{
    // Right wall
    if (ball->x > SCREEN_WIDTH - BALL_RADIUS)
    {
        ball->x = SCREEN_WIDTH - BALL_RADIUS;
        ball->vx *= -WALL_RESTITUTION;
    }

    // Left wall
    if (ball->x < BALL_RADIUS)
    {
        ball->x = BALL_RADIUS;
        ball->vx *= -WALL_RESTITUTION;
    }

    // Floor
    if (ball->y > SCREEN_HEIGHT - BALL_RADIUS)
    {
        ball->y = SCREEN_HEIGHT - BALL_RADIUS;
        ball->vy *= -BALL_RESTITUTION;

        if (fabs(ball->vy) < MIN_BOUNCE_SPEED)
            ball->vy = 0;
    }
}

void ballCollision(Ball *balls)
{
    for (int i = 0; i < MAX_BALLS; i++)
    {
        for (int j = i + 1; j < MAX_BALLS; j++)
        {
            double dx = balls[j].x - balls[i].x;
            double dy = balls[j].y - balls[i].y;

            double distSq = dx * dx + dy * dy;

            if (distSq >= BALL_DIAMETER * BALL_DIAMETER)
                continue;

            double distance = sqrt(distSq);

            if (distance == 0.0)
                continue;

            // Collision normal
            double nx = dx / distance;
            double ny = dy / distance;

            // Separate overlapping balls
            double overlap = BALL_DIAMETER - distance;

            balls[i].x -= nx * overlap * 0.5;
            balls[i].y -= ny * overlap * 0.5;

            balls[j].x += nx * overlap * 0.5;
            balls[j].y += ny * overlap * 0.5;

            // Relative velocity
            double rvx = balls[j].vx - balls[i].vx;
            double rvy = balls[j].vy - balls[i].vy;

            // Velocity along the collision normal
            double velAlongNormal = rvx * nx + rvy * ny;

            // Already separating
            if (velAlongNormal > 0)
                continue;

            // Compute impulse
            double impulse = -(1.0 + BALL_RESTITUTION) * velAlongNormal;
            impulse /= 2.0; // equal masses

            // Apply impulse
            balls[i].vx -= impulse * nx;
            balls[i].vy -= impulse * ny;

            balls[j].vx += impulse * nx;
            balls[j].vy += impulse * ny;
        }
    }
}

void updateBalls(Ball *balls, float dt)
{
    for (int i = 0; i < MAX_BALLS; i++)
    {
        balls[i].vy += GRAVITY * dt;

        balls[i].x += balls[i].vx * dt;
        balls[i].y += balls[i].vy * dt;

        checkWallCollision(&balls[i]);
    }
}

void drawBalls(Ball *balls)
{
    for (int i = 0; i < MAX_BALLS; i++)
    {
        DrawCircle((int)balls[i].x,
                   (int)balls[i].y,
                   BALL_RADIUS,
                   RED);
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Particle Simulation");
    SetTargetFPS(60);

    srand(time(NULL));

    Ball balls[MAX_BALLS];

    for (int i = 0; i < MAX_BALLS; i++)
    {
        balls[i].x = rand() % SCREEN_WIDTH;
        balls[i].y = rand() % SCREEN_HEIGHT;

        balls[i].vx = rand() % 401 - 200;
        balls[i].vy = rand() % 201 - 100;
    }

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        updateBalls(balls, dt);
        ballCollision(balls);

        BeginDrawing();
        ClearBackground(BLACK);

        drawBalls(balls);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
