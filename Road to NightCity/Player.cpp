#include "Player.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <iostream>

Player::Player(int playerlife, int playerdamage, int playermaxlife, float playerwide, float playerheight, float playerpositionx, float playerpositiony)
	: Entity("Player", playerlife, playerdamage, playermaxlife, playerwide, playerheight, playerpositionx, playerpositiony)
{
}

void Player::touchesdeplacement() {
	const bool* toucheskeyboard = SDL_GetKeyboardState(nullptr);
	dx = static_cast<float>(toucheskeyboard[SDL_SCANCODE_LEFT]) - static_cast<float>(toucheskeyboard[SDL_SCANCODE_RIGHT]);
	dy = static_cast<float>(toucheskeyboard[SDL_SCANCODE_DOWN]) - static_cast<float>(toucheskeyboard[SDL_SCANCODE_UP]);
}

void Player::deplacerDrone(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f || dy != 0.0f) {
		affichage.Drone.x -= dx * vitesseDrone * temps.deltaTemps;
		affichage.Drone.x = std::clamp(affichage.Drone.x, affichage.depart.x - margeDrone, affichage.depart.x + margeDrone);
		affichage.Drone.y += dy * vitesseDrone * temps.deltaTemps;
		affichage.Drone.y = std::clamp(affichage.Drone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.Drone.h);
	}
}

void Player::deplacerPlayerprojectile(Temps& temps, Affichage& affichage, Projectile& projectile) {
	if (dx != 0.0f) {
		//projectile.projectile.x -= dx * vitessePlayerProjectile * temps.deltaTemps;
		//projectile.projectile.x = std::clamp(projectile.projectile.x, affichage.depart.x, affichage.depart.x);
	}
}