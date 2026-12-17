#include "HeavyDrone.h"
#include <SDL3/SDL_scancode.h>
#include <iostream>
void HeavyDrone::HeavyDroneMovement(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f) {
		affichage.HeavyDrone.x -= 100 * vitesseHeavyDrone * temps.deltaTemps;
		affichage.HeavyDrone.x = std::clamp(affichage.HeavyDrone.x, 0.0f, static_cast<float>(affichage.hauteur) - affichage.HeavyDrone.h);
	}
	
}

void HeavyDrone::HeavyDroneprojectile(Temps& temps, Affichage& affichage) {

}