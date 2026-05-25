#include "raylib.h"

// start butonu için kullandım.
Rectangle startButton;

// start butonunun konumunu belirledim (koordinatları mainden aldım)
void InitMenu(int screenWidth, int screenHeight) {
    startButton.x = screenWidth / 2 - 100 ;
    startButton.y = screenHeight / 2 - 100 ;
    startButton.width = 200;
    startButton.height = 80;
}

// fare start butonunun üsünde mi? || sol tıka basıldı mı?
int UpdateMenu(Vector2 mouse) {
    if (CheckCollisionPointRec(mouse, startButton)) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            return 1; // oyuna başla.game satate=1
        }
    }
    return 0;
}

// MENÜ ÇİZİM FONKSİYONU 
void DrawMenu(int screenWidth, int screenHeight) {
    
    // Kutunun genişliğini metne göre otomatik olarak ayarlıyoruz.
    int titleFontSize = 60; //fontu istediğim zaman toplu değiştiriyim diye bir değişkene atadım.
    char *titleText = "PROJECT DEFENCE"; // ismi pointera verdim,istediğimde geri almak için.
    
    // yazı genişliğini ne kadar olduğunu hesapladım ve depoladım çünkü ona göre kutu çizicem.
    int titleWidth = MeasureText(titleText, titleFontSize);
    
    // yazıyı sığdırmak için kutu büyüklüğü.
    int boxPadding = 200; 
    int boxWidth = titleWidth + boxPadding ;
    int boxHeight = 100; 
    
    // Metni ortaya almak için yaptım.
    int titleX = screenWidth / 2 - titleWidth / 2 ;
    int titleY = 80;
    
    // Kutuyu da ortaya aldım.
    int boxX = screenWidth / 2 - boxWidth / 2;
    int boxY = 60; // metinden daha yukarda olması için 20 piksel az yaptım.
    
    // Kutunun özellikleri.
    DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, RAYWHITE); 
    
    // metinin özellikleri.
    DrawText(titleText, titleX, titleY, titleFontSize, RAYWHITE);
     
    //  START yazısını butonun içine yazdırıyorum.
    DrawText("START", screenWidth / 2 - MeasureText("START", 40) / 2, startButton.y + 10, 40, RAYWHITE);
    DrawRectangleLines(startButton.x,startButton.y,startButton.width,startButton.height, RAYWHITE); 

    // oyunun amaçlarını yazdırmak için koordinat belirliyorum.
    int goalsStartY = 500;
    int goalsSpacing = 60; //  amaç Satırları arasındaki boşluk.
    
    // amaçları alt alta yazdırdım.
    DrawText("Goal 1: Place towers and prevent enemies from reaching the goal.", 100, goalsStartY, 20, RAYWHITE);
    DrawText("Goal 2: Kill at least 7 out of 10 enemies to advance to the next level.", 100, goalsStartY + goalsSpacing, 20, RAYWHITE);
    DrawText("Goal 3: If you successfully complete the level, you will advance to the next level.", 100, goalsStartY + (goalsSpacing * 2), 20, RAYWHITE);
    DrawText("made by: Baran Gürbüz & Abdulsamet Kasak", 300, goalsStartY + (goalsSpacing * 5), 30, RAYWHITE);
}
