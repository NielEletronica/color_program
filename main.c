#include <raylib.h>
#include <math.h>
#include <string.h>

const int screenWidth = 800;
const int screenHeight = 600;
const char *name = "Color Program";

#define MAX_PIXELS 10000

typedef struct{
    Vector2 pos;
    Color cor;
    float radius;
} Pixel;

typedef struct{
    int posX;
    int posY;
} Button;

Color TRANSPARENT = {0, 0, 0, 0};
Color cores[] = {WHITE, GRAY, BROWN, RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, LIGHTGRAY, BLACK};
char *s_cores[] = {"WHITE", "GRAY", "BROWN", "RED", "ORANGE", "YELLOW", "GREEN", "BLUE", "PURPLE", "LIGHTGRAY", "BLACK"};

int i_corSelecionada = 0;
int acao = 0;
int pixelCount = 0;
float radius = 20;

Color corFundo = BLACK;
Color colorBoxSelected = (Color){150, 141, 181, 127};
Color corSelecionada = WHITE;

const char *btns[] = {"P", "D", "B", "R", "+", "-"};

int main()
{
    Pixel pixels[MAX_PIXELS];
    

    InitWindow(screenWidth, screenHeight, name);
    SetTargetFPS(120);

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        BeginDrawing();
        ClearBackground(corFundo);

        Rectangle area = {0, 0, 800, 80};
        Rectangle area2 = {0, 80, 80, 720};
        
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && !CheckCollisionPointRec((Vector2){mouse.x + pixels[pixelCount].radius, mouse.y + pixels[pixelCount].radius}, area) && !CheckCollisionPointRec((Vector2){mouse.x + pixels[pixelCount].radius, mouse.y + pixels[pixelCount].radius}, area2) && acao == 0) {
            if (pixelCount < MAX_PIXELS) {
                pixels[pixelCount].pos = GetMousePosition();
                pixels[pixelCount].cor = corSelecionada;
                pixels[pixelCount].radius = radius;
                pixelCount++;
            }
        }
        
        for (int i = 0; i < pixelCount; i++) {
            DrawCircleV(pixels[i].pos, pixels[i].radius, pixels[i].cor);
        }
        
        Color fundo = (Color){200, 191, 231, 255};

        DrawRectangleRec(area, fundo);
        // DrawRectangle(area.x, area.y + 80, 80, 720, fundo);
        DrawRectangleRec(area2, fundo);
        DrawLineEx((Vector2){0, 90}, (Vector2){800, 90}, 20, WHITE);
        DrawLineEx((Vector2){90, 100}, (Vector2){90, 720}, 20, WHITE);

        for(int c = 0; c < sizeof(cores)/sizeof(cores[0]); ++c){
            Rectangle colorBox;

            colorBox.x = 10 + 60 * c;
            colorBox.y = 10;
            colorBox.width = 60;
            colorBox.height = 60;

            DrawRectangleRec(colorBox, cores[c]);

            if(CheckCollisionPointRec(mouse, colorBox)){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    corSelecionada = cores[c];
                    i_corSelecionada = c;
                }
            }
        }

        for(int b = 0; b < sizeof(btns)/sizeof(btns[0]); ++b){
            Rectangle button;

            button.x = 10;
            button.y = 120 + 60 * b;
            button.width = 60;
            button.height = 60;

            DrawText(btns[b], 20, 120 + 60 * b, 60, WHITE);
            // DrawRectangleRec(button, TRANSPARENT);
            DrawRectangleRec(button, (CheckCollisionPointRec(mouse, button) && IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? colorBoxSelected : TRANSPARENT));

            if(CheckCollisionPointRec(mouse, button)){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    acao = b;
                    
                    if(b == 1){ // delete
                        pixelCount = 0;
                    }
                    else if(b == 2){ //bucket
                        corFundo = corSelecionada;
                    }
                    else if(b == 3){ //reset
                        corFundo = BLACK;
                        pixelCount = 0;
                        acao = 0;
                        radius = 20;
                        corSelecionada = WHITE;
                    }
                    else if(b == 4){ // aumentar raio
                        radius += 5;
                        acao = 0;
                    }
                    else if(b == 5){ //diminuir raio
                        radius -= 5;    
                         acao = 0;
                    }
                }
            }
        }

        SetWindowTitle(TextFormat("%s | FPS: %d | Selected Color: %s | Radius: %f", name, GetFPS(), s_cores[i_corSelecionada], radius));
        
        EndDrawing();
    }

    CloseWindow();

    return 0;
}