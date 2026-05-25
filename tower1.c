#include <stdio.h>

extern int money;
extern int lives;

#define CELL_SIZE 80
#define PANEL_HEIGHT 180

#define EMPTY 0
#define BASIC 1
#define FAST 2
#define STRONG 3

struct Cell {
    int towerType; 
    float gap; // Kulenin ateş ettikten sonra beklediği süre.
};

struct TowerStats {//özellikleri için.
    float range;
    float fireRate;
    int damage;
    int price;
};

// Değişkenler
struct Cell grid[ROW][COLUMN]; // 9-16 sistemi için.
struct TowerStats towerStats[4];// 0-1-2-3ü burada sakladım.

int selectedTower = EMPTY;
int selectedRow = -1;// en başta mouse imlecini olmayan bir yere koymak için -1 yazdım.
int selectedCol = -1;

// Fonksiyonlar
void firstTowers(void) {
    towerStats[BASIC].range = 160;
    towerStats[BASIC].fireRate = 1.0f;
    towerStats[BASIC].damage = 15;
    towerStats[BASIC].price = 40;

    towerStats[FAST].range = 200;
    towerStats[FAST].fireRate = 0.5f;
    towerStats[FAST].damage = 5;
    towerStats[FAST].price = 30;

    towerStats[STRONG].range = 100;
    towerStats[STRONG].fireRate = 2.0f;
    towerStats[STRONG].damage = 30;
    towerStats[STRONG].price = 60;
}

void UpdateTowers(Vector2 mouse, int arr[ROW][COLUMN]) {
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        selectedTower = EMPTY; 
        selectedRow = -1; 
        selectedCol = -1;// iptal etmek için sağ tıka atadım.
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
      if (mouse.y > 900 - PANEL_HEIGHT) {
            if (mouse.x < 150){
				if(money >= towerStats[BASIC].price)
				{
					if(selectedTower == BASIC) money += towerStats[BASIC].price;
					if(selectedTower == FAST) money += towerStats[FAST].price;
					if(selectedTower == STRONG) money += towerStats[STRONG].price;
					selectedTower = BASIC;
					money = money - towerStats[BASIC].price;
				}
			}
            else if (mouse.x < 300){
				if(money>=towerStats[FAST].price){
					if(selectedTower == BASIC) money += towerStats[BASIC].price;
					if(selectedTower == FAST) money += towerStats[FAST].price;
					if(selectedTower == STRONG) money += towerStats[STRONG].price;
					selectedTower = FAST;
					money = money - towerStats[FAST].price;
				}
			}
            else if (mouse.x < 450){
				if(money>=towerStats[STRONG].price){
					if(selectedTower == BASIC) money += towerStats[BASIC].price;
					if(selectedTower == FAST) money += towerStats[FAST].price;
					if(selectedTower == STRONG) money += towerStats[STRONG].price;
					selectedTower = STRONG;
					money = money - towerStats[STRONG].price;
				}
			}
            selectedRow = -1; 
            selectedCol = -1;
        } 
        else {
            int col = mouse.x / CELL_SIZE;//kuleyi seçerken sadece içine tıklamak zor olduğu için tüm sütunu kule seçme yaptım.
            int row = mouse.y / CELL_SIZE;
            
            if (row >= 0 && row < ROW && col >= 0 && col < COLUMN) {// kule için sınır değerleri kontrol ediyorum.
                if (grid[row][col].towerType != EMPTY) {//kuleyi seçmek için
                    selectedRow = row; 
                    selectedCol = col; 
                    selectedTower = EMPTY;
                } 
                // YENİ KULE YERLEŞTİRME
                else if (arr[row][col] != 1 && selectedTower != EMPTY) {//eğer düşman yolu değilse ve bir kule seçtiysek o kuleyi kutucuğa yerleştirir.
                    grid[row][col].towerType = selectedTower;
                    grid[row][col].gap = 0.0f; // Kuleyi koyduğumuzda süresi sıfırdan başlar
                    selectedRow = row; 
                    selectedCol = col; 
                    selectedTower = EMPTY; 
                }
            }
        }
    }
}

void DrawTowersOnly(int arr[ROW][COLUMN], Vector2 mouse) {
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COLUMN; c++) {
            if (grid[r][c].towerType != EMPTY) {
                int cx = c * CELL_SIZE + CELL_SIZE/2;//kuleyi yerleştirirken kutucuğun tam ortasına yerleştirmek için biraz daha aşağı çektim koordinatları.
                int cy = r * CELL_SIZE + CELL_SIZE/2;

                if (grid[r][c].towerType == BASIC) {//tüm şekilleri aşağıdaki gri alana tek tek çizme koordinatlara göre.
                    DrawCircle(cx, cy, 20, BLUE);
                } else if (grid[r][c].towerType == FAST) {
                    DrawRectangle(cx-15,cy-15,30,30,ORANGE);
                } else if (grid[r][c].towerType == STRONG) {
                    DrawRectangle(cx-20, cy-20, 40, 40, RED);
                }

                struct TowerStats t = towerStats[grid[r][c].towerType];//menzil için .
                DrawCircleLines(cx, cy, t.range, YELLOW);
            }
        }
    }
 } 

 void DrawTowerUI(void) {
    DrawRectangle(0, 900 - PANEL_HEIGHT, 1280, PANEL_HEIGHT, DARKGRAY);// en alta büyük bir alan ayırmak için yaptım.özellikleri yerleştireceğim.

    DrawRectangle(20, 900 - 130, 100, 80, GRAY);//basic kulesi için.
    DrawCircle(70, 900 - 95, 20, BLUE);
    DrawText("BASIC", 25, 900 - 125, 10, WHITE);
    DrawText("R:160 D:15 P:40", 35, 900 - 65, 10, WHITE); 
    
    if (selectedTower == BASIC) {//hangi kuleyi seçtiğim belli olsun diye minik bir çerçeve.
        DrawRectangleLines(20, 900 - 130, 100, 80, YELLOW);
    }

    DrawRectangle(170, 900 - 130, 100, 80, GRAY);//fast kulesi için.
    DrawRectangle(205, 900 - 110, 30, 30, ORANGE); 
    DrawText("FAST", 175, 900 - 125, 10, WHITE);
    DrawText("R:200 D:5 P:30", 185, 900 - 65, 10, WHITE); //özelliklerini belirtmek için.
    
    if (selectedTower == FAST) {
        DrawRectangleLines(170, 900 - 130, 100, 80, YELLOW); // eğer fast kulesini seçtiysem diye çerçeve yapar.
    }

    DrawRectangle(320, 900 - 130, 100, 80, GRAY);//strong kulesi için.
    DrawRectangle(350, 900 - 115, 40, 40, RED);
    DrawText("STRONG", 325, 900 - 125, 10, WHITE);
    DrawText("R:100 D:30 P:60", 335, 900 - 65, 10, WHITE); //özelliklerini belirtmek için.
    
    if (selectedTower == STRONG) {
        DrawRectangleLines(320, 900 - 130, 100, 80, YELLOW);// eğer strong kulesini seçtiysem diye çerçeve yapar.
    }
    
    char moneyText[32];
	sprintf(moneyText, "PARA: %d", money);
	DrawText(moneyText, 1100, 900 - 160, 25, YELLOW);

	char livesText[32];
	sprintf(livesText, "CAN: %d", lives);
	DrawText(livesText, 1100, 900 - 130, 25, RED);
}

// --- YENİ: ATEŞ ETME FONKSİYONU ---
void TowersShoot(struct enemy1 enemyArray[], int maxEnemyCount) {
    
    // Her karede geçen zamanı alır
    float deltaTime = GetFrameTime(); 

    // Bütün ızgarayı (grid) tarıyoruz
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COLUMN; c++) {
            
            // Eğer o hücrede bir kule varsa
            if (grid[r][c].towerType != EMPTY) {
                
                // Kulenin bekleme süresini artır
                grid[r][c].gap += deltaTime; 
                
                struct TowerStats t = towerStats[grid[r][c].towerType];
                
                // Kulenin ateş etme süresi geldiyse
                if (grid[r][c].gap >= t.fireRate) {
                    
                    int cx = c * CELL_SIZE + CELL_SIZE / 2; 
                    int cy = r * CELL_SIZE + CELL_SIZE / 2; 
                    
                    // Menzile giren düşman var mı diye bakıyoruz
                    for (int i = 0; i < maxEnemyCount; i++) {
                        
                        // Sadece hayatta olan düşmanlara ateş et
                        if (enemyArray[i].alive == 1) { 
                            
                            // İki nokta arasındaki mesafeyi hesapla (Pisagor mantığı)
                            float farkX = enemyArray[i].position.x - cx;
                            float farkY = enemyArray[i].position.y - cy;
                            
                            float mesafeKaresi = (farkX * farkX) + (farkY * farkY);
                            float menzilKaresi = t.range * t.range;
                            
                            // Düşman menzilin içindeyse vur
                            if (mesafeKaresi <= menzilKaresi) {
                                
                                // Düşmanın canını düşür
                                enemyArray[i].health -= t.damage;
                                
                                // Canı sıfıra indiyse öldür
                                if (enemyArray[i].health <= 0) {
                                    enemyArray[i].alive = 0; 
                                }
                                
                                // Vuruş efekti: Kulenin merkezinden düşmana sarı lazer çiz
                                DrawLineEx((Vector2){cx, cy}, enemyArray[i].position, 3.0f, YELLOW);
                                
                                // Ateş ettik, süreyi tekrar sıfırla
                                grid[r][c].gap = 0.0f;
                                
                                // Sadece bir hedefe vurması için döngüden çık
                                break; 
                            }
                        }
                    }
                }
            }
        }
    }
}
