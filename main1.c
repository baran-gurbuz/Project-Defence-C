#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define ROW 9
#define COLUMN 16

#include "menu1.c"
#include "map1.c"
#include "enemy1.c"
#include "tower1.c"

int money = 100;		//oyuncu parası
int lives = 3;			//oyuncu canı
int level = 1;			

int main(void) {
   
   int i,j,goaly;
   float levelScreenTimer;
   
    const int screenWidth = 1280;
    const int screenHeight = 900;
    const int tileSize = 80;

    InitWindow(screenWidth, screenHeight, "Project Defense");
    InitMenu(screenWidth,screenHeight);
    SetTargetFPS(60);

	int arr[ROW][COLUMN]={0};
	Vector2 mpath[100];			//patikanın koordinatları
	int mpathCount;

	randommap(arr, mpath, &mpathCount);
	
	struct enemy1 enemy[10] = {0};

	for(i=0; i<10; i++)
	{
		enemy[i].health = 50;
	}

	float spawnTimer = 1.5;
	float spawnInterval = 2.0; 
	int enemyCount = 0;

	firstTowers();
	
		for(i=0; i<9; i++)		//hedefin koordinatları
	{
		if(arr[i][15]==1) goaly = i * 80 + 40;
	}
	
	int gameState=0;
	
    while (!WindowShouldClose()) {
		
	  Vector2 mouse = GetMousePosition();
	  
	  if (gameState == 0) {							//başlangıç menüsü
		if (UpdateMenu(mouse) == 1) gameState = 1;
			BeginDrawing();
			ClearBackground(BLACK);
			DrawMenu(screenWidth, screenHeight);
		EndDrawing();
		} 
		else if(gameState==1){					//oyun oynanış
			
			if(lives==0) gameState = 3;
			
			spawnTimer += GetFrameTime();
			if(spawnTimer >= spawnInterval && enemyCount < 10) {			//düşman spawnı
				enemy[enemyCount].position = mpath[1];
				enemy[enemyCount].speed = 2.0;
				enemy[enemyCount].alive = 1;
				enemy[enemyCount].currentwaypoint = 1;
				enemyCount++;
				spawnTimer = 0;
			}
			UpdateTowers(mouse, arr);

			BeginDrawing();
            ClearBackground(DARKGREEN);

            for (i = 0; i < ROW; i++) {
                for (j = 0; j < COLUMN; j++) {  
                    if (arr[i][j] == 1) {
                        DrawRectangle(j * tileSize, i * tileSize, tileSize, tileSize, BEIGE);
                    }
                    DrawRectangleLines(j * tileSize, i * tileSize, tileSize, tileSize, GetColor(0x005500FF)); 
                }
            }
            DrawPoly((Vector2){1240, goaly}, 5, 30, 0, YELLOW);	//hedefin çizilmesi 
            DrawTowersOnly(arr, mouse);
            
			for(int i = 0; i < 10; i++) {
				enemymove(&enemy[i], mpath, mpathCount);
				if(enemy[i].alive)
				DrawCircle(enemy[i].position.x, enemy[i].position.y, 20, RED);
				}
			
			DrawTowerUI();
			TowersShoot(enemy, 10);

        EndDrawing();
		}
		if (enemyCount == 10 && gameState == 1) {
            int allDead = 1;
            for (i = 0; i < 10; i++)
                if (enemy[i].alive) { allDead = 0; break; }
            if (allDead) {											//sıfırlama
                gameState = 2;
                levelScreenTimer = 0;
                level++;
                money = 100 + (level * 10);
                enemyCount = 0;
                spawnTimer = 0;
                for (i = 0; i < 10; i++) {
                    enemy[i].health = 50 + (level * 10);
                    enemy[i].alive = 0;
					}
                for (i = 0; i < ROW; i++)
                    for (j = 0; j < COLUMN; j++)
                        arr[i][j] = 0;
                mpathCount = 0;
                for (i = 0; i < 100; i++) {
                    mpath[i].x = 0;
                    mpath[i].y = 0;
					}
                randommap(arr, mpath, &mpathCount);
                for (i = 0; i < 9; i++)
                    if (arr[i][15] == 1) goaly = i * 80 + 40;
                for (int r = 0; r < ROW; r++)
                    for (int c = 0; c < COLUMN; c++)
                        grid[r][c].towerType = EMPTY;
            }
        }
		if (gameState == 2) {						//level menüsü
			levelScreenTimer += GetFrameTime();
			BeginDrawing();
				ClearBackground(BLACK);
				char levelText[32];
				sprintf(levelText, "LEVEL %d", level);
				DrawText(levelText, screenWidth/2 - MeasureText(levelText, 60)/2, screenHeight/2 - 30, 60, WHITE);
			EndDrawing();
			lives = 3;
			if (levelScreenTimer >= 3.0) {
				levelScreenTimer = 0;
				gameState = 1;
				}
			}
		if (gameState == 3) {						//kaybettiniz ekranı
			levelScreenTimer += GetFrameTime();
			BeginDrawing();
				ClearBackground(BLACK);
				DrawText("KAYBETTINIZ", screenWidth/2 - MeasureText("KAYBETTINIZ", 60)/2, screenHeight/2 - 30, 60, WHITE);
			EndDrawing();
		if (levelScreenTimer >= 3.0f) 
        break;

		}
	}
    CloseWindow();
    return 0;
}
