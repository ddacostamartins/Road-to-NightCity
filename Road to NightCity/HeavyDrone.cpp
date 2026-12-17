#include "HeavyDrone.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm> // Nécessaire pour std::clamp
#include <cmath>     // Nécessaire pour std::abs
#include <iostream>
#include <chrono>
#include <thread>
#include "Projectile.h"

HeavyDrone::HeavyDrone(int heavydronelife, int heavydronedamage, int heavydronemaxlife, float heavydronewide, float heavydroneheight, float heavydronepositionx, float heavydronepositiony)
	: Enemy(heavydronelife, heavydronedamage, heavydronemaxlife, heavydronewide, heavydroneheight, heavydronepositionx, heavydronepositiony)
{
}
int HeavyDrone::Timetoshoot(int startingcount) {
    for (int i = startingcount; i >= 0; --i) {



        if (i > 0) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
    return startingcount;
}

std::vector<Projectile*> heavyDroneprojectiles;
void HeavyDrone::HeavyDroneprojectile(Temps& temps, Affichage& affichage) {

    if (Timetoshoot(5) == 1) {
        Projectile* p = new Projectile();
        p->projectileX = affichage.rectHeavyDrone.x;
        p->projectileY = affichage.rectHeavyDrone.y + (affichage.rectHeavyDrone.h / 2.0f);
        heavyDroneprojectiles.push_back(p);
    }


    for (int i = 0; i < static_cast<int>(heavyDroneprojectiles.size()); ) {
        Projectile* p = heavyDroneprojectiles[i];
        p->projectileX -= 300.0f * temps.deltaTemps;


        if (p->projectileX < 0.0f) {
            delete p;
            heavyDroneprojectiles.erase(heavyDroneprojectiles.begin() + i);
        }
        else {
            i++;
        }
    }
}
