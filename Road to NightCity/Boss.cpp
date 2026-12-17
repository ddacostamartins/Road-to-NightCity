#include "Boss.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm> // Nécessaire pour std::clamp
#include <cmath>     // Nécessaire pour std::abs
#include <iostream>
#include <chrono>
#include <thread>
#include "Projectile.h"
Boss::Boss(int bosslife, int bossdamage, int bossmaxlife, float bosswide, float bossheight, float bosspositionx, float bosspositiony)
	: Enemy(bosslife, bossdamage, bossmaxlife, bosswide, bossheight, bosspositionx, bosspositiony)
{

}
int Boss::Timetoshoot(int startingcount) {
    for (int i = startingcount; i >= 0; --i) {



        if (i > 0) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
    return startingcount;
}

std::vector<Projectile*> bossprojectiles;
void Boss::Bossprojectile(Temps& temps, Affichage& affichage) {

    if (Timetoshoot(5) == 1) {
        Projectile* p = new Projectile();
        p->projectileX = affichage.rectBoss.x;
        p->projectileY = affichage.rectBoss.y + (affichage.rectBoss.h / 2.0f);
        bossprojectiles.push_back(p);
    }


    for (int i = 0; i < static_cast<int>(bossprojectiles.size()); ) {
        Projectile* p = bossprojectiles[i];
        p->projectileX -= 300.0f * temps.deltaTemps;


        if (p->projectileX < 0.0f) {
            delete p;
            bossprojectiles.erase(bossprojectiles.begin() + i);
        }
        else {
            i++;
        }
    }
}
void Boss::Phase2()
{
	
}
