#include "HeavyDrone.h"
#include <SDL3/SDL_scancode.h>
#include <iostream>
void HeavyDrone::HeavyDroneMovement(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f) {
		affichage.HeavyDrone.x -= dx * vitesseHeavyDrone * temps.deltaTemps;
		affichage.HeavyDrone.x = std::clamp(affichage.HeavyDrone.x, 0.0f, static_cast<float>(affichage.hauteur) - affichage.HeavyDrone.h);
	}
	if (affichage.HeavyDrone.y == 0) {
		affichage.HeavyDrone.y += dy * vitesseHeavyDrone * temps.deltaTemps;
		affichage.HeavyDrone.y = std::clamp(affichage.HeavyDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.HeavyDrone.h);
	}
	else if (affichage.HeavyDrone.y == 400) {
		affichage.HeavyDrone.y -= dy * vitesseHeavyDrone * temps.deltaTemps;
		affichage.HeavyDrone.y = std::clamp(affichage.HeavyDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.HeavyDrone.h);
	}
	else if (affichage.HeavyDrone.y > 0) {
		affichage.HeavyDrone.y -= dy * vitesseHeavyDrone * temps.deltaTemps;
		affichage.HeavyDrone.y = std::clamp(affichage.HeavyDrone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.HeavyDrone.h);
	}
}

void HeavyDrone::HeavyDroneprojectile(Temps& temps, Affichage& affichage) {

}