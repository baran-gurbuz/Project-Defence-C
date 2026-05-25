#include "raylib.h"
#include <math.h>

extern int lives;

struct enemy1 {
    Vector2 position;
    float speed;
    int alive;
    int currentwaypoint;
    int health;
};

void enemymove(struct enemy1 *enemy, Vector2 path[], int pathCount) {
    if (!enemy->alive) return;

    Vector2 hedef = path[enemy->currentwaypoint];

    float dx = hedef.x - enemy->position.x;
    float dy = hedef.y - enemy->position.y;
    float mesafe = sqrtf(dx * dx + dy * dy);

    if (mesafe < 4.0) {
        enemy->currentwaypoint++;
        if (enemy->currentwaypoint >= pathCount) {
            enemy->alive = 0;
            lives--;
        }
    } else {
        enemy->position.x += (dx / mesafe) * enemy->speed;
        enemy->position.y += (dy / mesafe) * enemy->speed;
    }
}
