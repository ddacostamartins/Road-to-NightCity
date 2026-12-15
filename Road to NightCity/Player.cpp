#include "Player.h"
#include <SDL3/SDL_scancode.h>
#include <iostream>

void Player::touchesdeplacement() {
	const bool* toucheskeyboard = SDL_GetKeyboardState(nullptr);
	dx = static_cast<float>(toucheskeyboard[SDL_SCANCODE_LEFT]) - static_cast<float>(toucheskeyboard[SDL_SCANCODE_RIGHT]);
	dy = static_cast<float>(toucheskeyboard[SDL_SCANCODE_DOWN]) - static_cast<float>(toucheskeyboard[SDL_SCANCODE_UP]);
};

/*void Player::touchestire() {
	const bool* touchesmouse = SDL_GetMouseState(nullptr);
	if (touchesmouse[SDL_BUTTON_LEFT]) {
		
		
	}
};*/

void Player::deplacerDrone(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f || dy != 0.0f) {
		affichage.Drone.x -= dx * vitesseDrone * temps.deltaTemps;
		affichage.Drone.x = std::clamp(affichage.Drone.x, affichage.depart.x - margeDrone, affichage.depart.x + margeDrone);
		affichage.Drone.y += dy * vitesseDrone * temps.deltaTemps;
		affichage.Drone.y = std::clamp(affichage.Drone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.Drone.h);
	}
};

void Player::deplacerPlayerprojectile(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f || dy != 0.0f) {
		playerprojectile.x -= dx * vitessePlayerProjectile * temps.deltaTemps;
		playerprojectile.x = std::clamp(playerprojectile.x, affichage.depart.x, affichage.depart.x);
		playerprojectile.y += dy * vitessePlayerProjectile * temps.deltaTemps;
		playerprojectile.y = std::clamp(playerprojectile.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.Drone.h);
	}
};