#include "LightDrone.h"
#include <SDL3/SDL_scancode.h>
#include <iostream>
void LightDrone::LightDroneMovement(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f) {
		affichage.LightDrone.x -= dx * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.x = std::clamp(affichage.LightDrone.x, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	if (affichage.LightDrone.y == 0) {
		affichage.LightDrone.y += dy * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	else if (affichage.LightDrone.y == 400) {
		affichage.LightDrone.y -= dy * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	else if (affichage.LightDrone.y > 0) {
		affichage.LightDrone.y -= dy * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
}

	inline void LightDrone::LightDroneprojectile(Temps & temps, Affichage & affichage) {

	}
