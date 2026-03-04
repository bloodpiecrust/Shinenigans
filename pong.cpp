#include <raylib.h>
#include <iostream>

using namespace std;

int playerscore = 0;
int cpuscore = 0;

class Ball{
public:
float x , y ;
int speed_x , speed_y;
int radius;

void draw(){

 DrawCircle(x , y , radius , WHITE);
}

void update()
{
    x += speed_x;
    y += speed_y;

    if (y + radius >= GetScreenHeight() || y - radius <= 0){
        speed_y *= -1;
    }
    if (x + radius >= GetScreenWidth()){
        cpuscore++;
        speed_x *= -1;
    } 
    if ( x - radius <= 0)
    {
        playerscore++;
        speed_x *= -1;
    }
}

};

class paddle{
protected:
void limitmovement(){
        if (y <= 0){y = 0;}
    if (y + height >= GetScreenHeight()){
        y = GetScreenHeight() - height;
}
};
public:
float x , y;
float width , height;
int speed;

void draw(){
DrawRectangle(x,y,width,height ,WHITE);
}

void update( ){
    if(IsKeyDown(KEY_UP))
    {
        y = y - speed;
    }
    if(IsKeyDown(KEY_DOWN))
    {
        y = y + speed;
    }
    limitmovement();
}
};

class CpuPaddle: public paddle{

    public:

    void update(int ball_y){
        if(y + height/2 > ball_y){
            y -= speed;
        }
         if(y + height/2 <= ball_y){
            y += speed;
        }
        limitmovement();
    }

};
Ball ball;
paddle player;
CpuPaddle cpu;

int main(){

    cout << "starting game!!" << endl;
    const int ScreenWidth = 1200;
    const int ScreedHeight = 800;
// ball
    ball.radius = 20;
    ball.x = ScreenWidth/2;
    ball.y = ScreedHeight/2;
    ball.speed_x = 7;
    ball.speed_y = 7;
// player
    player.width = 25;
    player.height = 120;
    player.x = ScreenWidth - player.width - 10;
    player.y = ScreedHeight/2 - player.height/2;
    player.speed = 6;
// cpu
    cpu.height = 120;
    cpu.width = 25;
    cpu.x = 10;
    cpu.y = ScreedHeight/2 - cpu.height/2;
    cpu.speed = 6;
    InitWindow(ScreenWidth , ScreedHeight , "Da pongy pong!!");
    SetTargetFPS(60);
    while (WindowShouldClose() == false){
        
        //movement
        ball.update();
        player.update();
        cpu.update(ball.y);
        //check for call
        if (CheckCollisionCircleRec(Vector2{ball.x , ball.y}, ball.radius , Rectangle{player.x,player.y,player.width,player.height})){
            ball.speed_x *= -1;
        }
         if (CheckCollisionCircleRec(Vector2{ball.x , ball.y}, ball.radius , Rectangle{cpu.x,cpu.y,cpu.width,cpu.height})){
            ball.speed_x *= -1;
        }
        //drawing
        ClearBackground(BLACK);
        BeginDrawing();
        DrawLine(ScreenWidth/2 , 0 , ScreenWidth/2 , ScreedHeight ,  RED);
        ball.draw();
        player.draw();
        cpu.draw();
        DrawText(TextFormat("%i",cpuscore),ScreenWidth/4 - 20,20,80,WHITE);
        DrawText(TextFormat("%i",playerscore),3*ScreenWidth/4 - 20,20,80,WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}