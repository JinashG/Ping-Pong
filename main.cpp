#include <raylib.h>
#include <iostream>
#include <raymath.h>

using namespace std;
int player_score = 0;
int cpu_score = 0;

Color primary = Color{172,223,119,255};
Color light = Color{146,210,80,255};
Color dark = Color{123,193,51,255};
Color secondary = Color{ 255,40,0,255};

class Ball
{
public :
float x,y;
int speedX,speedY;
int radius;

void Draw()
{
    DrawCircle(x ,y, radius ,secondary);
}

void Update()
{
    x += speedX;
    y += speedY;

    if(y+radius>= GetScreenHeight()|| y-radius<=0)
    {
        speedY*=-1;
    }
    if(x+radius>= GetScreenWidth()){
        cpu_score++;
        ResetBall();
    }
    if(x-radius<=0)
    {
        player_score++;
         ResetBall();
    }
}
void ResetBall()
{
    y=GetScreenHeight()/2;
    x=GetScreenWidth()/2;

    int speedChoice[2] ={1,-1};
    speedX*=speedChoice[GetRandomValue(0,1) ];
    speedY*=speedChoice[GetRandomValue(0,1)];
}
};

class Paddle{
protected:

void LimitedMovement()
{
    if(y<=0)
    {
        y=0;
    }
    if(y+height>=GetScreenHeight())
    {
        y= GetScreenHeight()- height;
    }
}

public:
float x,y;
float width,height;
int speed;

void Draw()
{
DrawRectangleRounded(Rectangle{x,y,width,height},0.8,0, WHITE);
}

void Update()
{
    if(IsKeyDown(KEY_UP))
    {
        y=y-speed;
    }
    if(IsKeyDown(KEY_DOWN))
    {
        y=y+speed;
    }
    LimitedMovement();
}
};

class CpuPaddle: public Paddle{
public:
void Update(int yball){

    if (y+height/2 > yball){
        y= y - speed;
    }
    if (y+height/2 <= yball){
        y= y + speed;
    }
    LimitedMovement();
}
};

Ball ball;
Paddle player;
CpuPaddle cpu;
int main(){

    int screenWidth =1064;
    int screenHeight=540;

    InitWindow(screenWidth,screenHeight,"Pong");
    SetTargetFPS(60);
    ball.radius = 20;
    ball.x= screenWidth/2;
    ball.y= screenHeight/2;
    ball.speedX=7;
    ball.speedY=7;


    player.height=120;
    player.width=25;
    player.x = screenWidth-player.width-10;
    player.y = screenHeight/2 - player.height/2;
    player.speed=7;


    cpu.height=120;
    cpu.width=25;
    cpu.x = 10;
    cpu.y = screenHeight/2 - cpu.height/2;
    cpu.speed=7;


    while(!WindowShouldClose())
    {
        BeginDrawing();

        ball.Update();
        player.Update();
        cpu.Update(ball.y);
        

        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius, Rectangle{player.x,player.y,player.width,player.height}))
        {
            ball.speedX *=-1;
        }
         if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius, Rectangle{cpu.x,cpu.y,cpu.width,cpu.height}))
        {
            ball.speedX *=-1;
        }
        ClearBackground(dark);
        DrawRectangle(screenWidth/2,0,screenWidth/2,screenHeight,light);
        DrawCircle(screenWidth/2,screenHeight/2,150,primary);
        DrawLine(screenWidth/2,0 , screenWidth/2 ,screenHeight, WHITE);
        ball.Draw();
        player.Draw();
        cpu.Draw();
        DrawText(TextFormat("%i",cpu_score),screenWidth/4-20, 20 , 80, WHITE);
        DrawText(TextFormat("%i",player_score),3*screenWidth/4-20, 20 , 80, WHITE);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;

} 