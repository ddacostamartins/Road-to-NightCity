#include "LightDrone.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm> // Nécessaire pour std::clamp
#include <cmath>     // Nécessaire pour std::abs
#include <iostream>
#include <chrono>
#include <thread>
#include "Projectile.h"

LightDrone::LightDrone(int lightdronelife, int lightdronedamage, int lightdronemaxlife, float lightdronewide, float lightdroneheight, float lightdronepositionx, float lightdronepositiony)
	: Enemy(lightdronelife, lightdronedamage, lightdronemaxlife, lightdronewide, lightdroneheight, lightdronepositionx, lightdronepositiony)
{	
}


int LightDrone::Timetoshoot(int startingcount) {
	for (int i = startingcount; i >= 0; --i) {
		


		if (i > 0) {
			std::this_thread::sleep_for(std::chrono::seconds(5));
		}
	}
	return startingcount;
}

std::vector<Projectile*> lightdroneprojectiles;
void LightDrone::LightDroneprojectile(Temps& temps, Affichage& affichage) {

    if (Timetoshoot(5) == 1) {
        Projectile* p = new Projectile();
        p->projectileX = affichage.rectLightDrone.x;
        p->projectileY = affichage.rectLightDrone.y + (affichage.rectLightDrone.h / 2.0f);
        lightdroneprojectiles.push_back(p);
    }


    for (int i = 0; i < static_cast<int>(lightdroneprojectiles.size()); ) {
        Projectile* p = lightdroneprojectiles[i];
        p->projectileX -= 300.0f * temps.deltaTemps;


        if (p->projectileX < 0.0f) {
            delete p;
            lightdroneprojectiles.erase(lightdroneprojectiles.begin() + i);
        }
        else {
            i++;
        }
    }
}
void LightDrone::GetHit(Affichage& affichage) {
 
}
//Use Timetoshoot(5) to shoot every 5 second

