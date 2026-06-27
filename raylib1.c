#include<raylib.h>


int main(){
  InitWindow(800,600,"hello");
  while(!WindowShouldClose()){
    BeginDrawing();

    ClearBackground(RAYWHITE);
    DrawText("hello world",300,250,20,BLACK);
    
    EndDrawing();
  }
  CloseWindow();
  return 0;
}


