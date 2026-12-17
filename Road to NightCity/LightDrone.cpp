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
Projectile* lightdroneprojectile = nullptr;

int LightDrone::Timetoshoot(int startingcount) {
	for (int i = startingcount; i >= 0; --i) {
		


		if (i > 0) {
			std::this_thread::sleep_for(std::chrono::seconds(5));
		}
	}
	return startingcount;
}

void LightDrone::LightDroneprojectile(Temps& temps, Affichage& affichage) {
	lightdroneprojectile = new Projectile;
	
	int value = Timetoshoot(5);
	if (value == 1) {
	

	}
	
}

//Use Timetoshoot(5) to shoot every 5 second

