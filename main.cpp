#include <iostream>
#include <raylib.h>

using namespace std;

class Ball
{
    public:
    //Posicion de la pelota
    float ball_x, ball_y;
    // Velocidad de la pelota
    int ball_speed_x = 7;
    int ball_speed_y = 7;   
    // Tamano de la pelota
    int ball_radius = 20;

    int cpu_score, player_score;

    //Dibuja la pelota
    void Draw()
    {
        DrawCircle(ball_x,ball_y,ball_radius, WHITE);
    }

    void Update()
    {
        // le da movimiento a la pelota
        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        // Sirve para medir colsiones y que la bolita no se salga de la pantall
        if( ball_y + ball_radius >= GetScreenHeight() || ball_y - ball_radius <= 0)
        {
            ball_speed_y *= -1;
        }
        if(ball_x + ball_radius >= GetScreenWidth()) //Cpu gana
        {
            cpu_score ++;
            ResetBall();
        }
        if(ball_x - ball_radius <= 0)
        {
            player_score ++;
            ResetBall();
        }
    }

    void ResetBall()
    {
        ball_y = GetScreenHeight()/2;
        ball_x = GetScreenWidth()/2; 

        int speed_choices[2] = {-1,1};
        ball_speed_x *= speed_choices[GetRandomValue(0,1)];
        ball_speed_y *= speed_choices[GetRandomValue(0,1)];
    }
};

class Paddle
{
    protected:
    void LimitMovement()
    {
        // Esto permite que el panel no se salga de la pantalla
        if(y <= 0)
        {
            y = 0;
        }
        if(y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height;
        }
    }

    public:
    // Posicion del panel
    float x, y;
    // Tamano del panel
    float width, height;
    // Moviminto del panel
    int speed;

    //Dibuja el panel
    void Draw()
    {
        DrawRectangle(x, y, width, height, WHITE);
    }

    // Permite al jugador mover la pelota
    void Update()
    {
        if(IsKeyDown(KEY_UP))
        {
            y = y - speed;
        }
        if(IsKeyDown(KEY_DOWN))
        {
            y = y + speed;
        }

        LimitMovement();
    }

};

class CpuPaddle: public Paddle
{
    public:

    void Update(int ball_y){

        // Algoritmo para seguir la pelota
        if(y + height/2 > ball_y)
        {
            y = y - speed;
        }
        if(y + height/2 < ball_y)
        {
            y = y + speed;
        }

        LimitMovement();
    }
};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main () {

    // Constantes para el tamano de la ventana
    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 800;
    cout << "Hello World" << endl;

    // Constantes del programa
    // Para la pelota
    ball.ball_x = 640;
    ball.ball_y = 400;

    // Para el panel del jugador
    player.width = 25;
    player.height = 120;
    player.x = SCREEN_WIDTH - player.width - 10;
    player.y = SCREEN_HEIGHT/2 - player.height/2;
    player.speed = 6;

    // Para el panel del rival
    cpu.width = 25;
    cpu.height = 120;
    cpu.x = 10;
    cpu.y = SCREEN_HEIGHT/2 - cpu.height/2;
    cpu.speed = 6;

    // Inicia la ventana
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong");
    SetTargetFPS(60);

    // Crea el bucle de la ventana, mientras que no se cierre seguira ejecutando el programa
    
    // Aqui va el bucle jugable
    while (WindowShouldClose() == false)
    {

        BeginDrawing();
            // Refresca la pantalla 
            ClearBackground(BLACK);

            // Actualizar posicion
            ball.Update();
            player.Update();
            cpu.Update(ball.ball_y);

            // Revisar las colisiones
            if(CheckCollisionCircleRec(Vector2{ball.ball_x, ball.ball_y}, ball.ball_radius, 
                Rectangle{player.x, player.y, player.width, player.height})){
                    ball.ball_speed_x *= -1;
            }

            if(CheckCollisionCircleRec(Vector2{ball.ball_x, ball.ball_y}, ball.ball_radius,
                Rectangle{cpu.x, cpu.y, cpu.width, cpu.height})){
                    ball.ball_speed_x *= -1;
                }

            // Dibujar figuras
            DrawLine(SCREEN_WIDTH/2,0,SCREEN_WIDTH/2, 800, WHITE);
            ball.Draw();
            player.Draw();
            cpu.Draw();
            DrawText(TextFormat("%i", ball.cpu_score), SCREEN_WIDTH/4 -20, 20, 80, WHITE);
            DrawText(TextFormat("%i", ball.player_score), 3*SCREEN_WIDTH/4 -20, 20, 80, WHITE);
        EndDrawing();
    }

    CloseWindow();
}