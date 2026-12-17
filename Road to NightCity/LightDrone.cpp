#include "LightDrone.h"
#include <SDL3/SDL_scancode.h>
#include <iostream>
void LightDrone::LightDroneMovement(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f) {
		affichage.LightDrone.x -= 100 * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.x = std::clamp(affichage.LightDrone.x, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	if (affichage.LightDrone.y == 0) {
		affichage.LightDrone.y += 100 * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	else if (affichage.LightDrone.y == 400) {
		affichage.LightDrone.y -= 100 * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
	else if (affichage.LightDrone.y > 0) {
		affichage.LightDrone.y -= 100 * vitesseLightDrone * temps.deltaTemps;
		affichage.LightDrone.y = std::clamp(affichage.LightDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.LightDrone.h);
	}
}
void LightDrone::LightDroneprojectile(Temps & temps, Affichage & affichage) {

}
