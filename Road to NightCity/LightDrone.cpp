#include "LightDrone.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm> // Nécessaire pour std::clamp
#include <cmath>     // Nécessaire pour std::abs
#include <iostream>

LightDrone::LightDrone(int lightdronelife, int lightdronedamage, int lightdronemaxlife, float lightdronewide, float lightdroneheihgt, float lightdronepositionx, float lightdronepositiony)
	: Enemy(lightdronelife, lightdronedamage, lightdronemaxlife, lightdronewide, lightdroneheihgt, lightdronepositionx, lightdronepositiony)
{
}

void LightDrone::LightDroneMovement(Temps& temps, Affichage& affichage) {
	// Déplacement horizontal (X)
	if (dx != 0.0f) {
		affichage.rectLightDrone.x -= dx * vitesseLightDrone * temps.deltaTemps;
		float maxX = static_cast<float>(affichage.largeur) - affichage.rectLightDrone.w;
		affichage.rectLightDrone.x = std::clamp(affichage.rectLightDrone.x, 0.0f, maxX);
	}

	// Déplacement vertical (Y) avec rebond entre le haut et le bas
	float maxY = static_cast<float>(affichage.hauteur) - affichage.rectLightDrone.h;

	if (affichage.rectLightDrone.y <= 0.0f) {
		dy = std::abs(dy); // Force le déplacement vers le bas
	}
	else if (affichage.rectLightDrone.y >= maxY) {
		dy = -std::abs(dy); // Force le déplacement vers le haut
	}

	affichage.rectLightDrone.y += dy * vitesseLightDrone * temps.deltaTemps;
	affichage.rectLightDrone.y = std::clamp(affichage.rectLightDrone.y, 0.0f, maxY);
}

void LightDrone::LightDroneprojectile(Temps& temps, Affichage& affichage) {

}