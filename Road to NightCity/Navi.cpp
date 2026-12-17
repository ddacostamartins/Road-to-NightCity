#include "Navi.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <iostream>
#include <chrono>
#include <thread>
#include "Projectile.h"
Navi::Navi(int navilife, int navidamage, int navimaxlife, float naviwide, float naviheight, float navipositionx, float navipositiony)
	: Enemy( navilife, navidamage, navimaxlife, naviwide, naviheight, navipositionx, navipositiony)
{
}


int Navi::Timetoshoot(int startingcount) {
    for (int i = startingcount; i >= 0; --i) {



        if (i > 0) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
    return startingcount;
}

std::vector<Projectile*> naviprojectiles;
void Navi::Naviprojectile(Temps& temps, Affichage& affichage) {

    if (Timetoshoot(5) == 1) {
        Projectile* p = new Projectile();
        p->projectileX = affichage.rectNavi.x;
        p->projectileY = affichage.rectNavi.y + (affichage.rectNavi.h / 2.0f);
        naviprojectiles.push_back(p);
    }


    for (int i = 0; i < static_cast<int>(naviprojectiles.size()); ) {
        Projectile* p = naviprojectiles[i];
        p->projectileX -= 300.0f * temps.deltaTemps;


        if (p->projectileX < 0.0f) {
            delete p;
            naviprojectiles.erase(naviprojectiles.begin() + i);
        }
        else {
            i++;
        }
    }
}
