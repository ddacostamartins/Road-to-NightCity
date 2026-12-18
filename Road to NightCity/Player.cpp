#include "Player.h"
#include "Affichage.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <iostream>
#include <cmath>     // Nécessaire pour std::abs
#include <chrono>
#include <thread>
#include "Projectile.h"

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

int Player::Timetoshoot(int startingcount) {
    for (int i = startingcount; i >= 0; --i) {



        if (i > 0) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
    return startingcount;
}

std::vector<Projectile*> playerprojectiles;
void Player::Playerprojectile(Temps& temps, Affichage& affichage) {

    if (Timetoshoot(5) == 1) {
        Projectile* p = new Projectile();
        p->projectileX = affichage.Drone.x;
        p->projectileY = affichage.Drone.y + (affichage.Drone.h / 2.0f);
        playerprojectiles.push_back(p);
    }


    for (int i = 0; i < static_cast<int>(playerprojectiles.size()); ) {
        Projectile* p = playerprojectiles[i];
        p->projectileX -= 300.0f * temps.deltaTemps;


        if (p->projectileX < 0.0f) {
            delete p;
            playerprojectiles.erase(playerprojectiles.begin() + i);
        }
        else {
            i++;
        }
    }
}