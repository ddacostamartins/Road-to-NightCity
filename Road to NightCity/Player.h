#pragma once
#include "Entity.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include "Event.h"
#include "temps.h"
#include "Deplacement.h"
#include "Projectile.h"
#include <vector>

class Affichage; // Déclaration anticipée pour éviter l'inclusion circulaire

class Player : public Entity
{
public:

	Player(int playerlife, int playerdamage = 1, int playermaxlife = 3, float playerwide = 128.0f, float playerheight = 128.0f, float playerpositionx = 100.0f, float playerpositiony = 150.0f);

	float dx = 0.0f;
	float dy = 0.0f;
	float vitesseDrone = 120.0f;
	float margeDrone = 100.0f;

	int vitessePlayerProjectile = 300;
	std::vector<Projectile*> playerProjectiles;
	void touchesdeplacement();
	void deplacerDrone(Temps& temps, Affichage& affichage);
	void deplacerPlayerprojectile(Temps& temps, Affichage& affichage, Projectile& projectile);
	int Timetoshoot(int startingcount);
	void Playerprojectile(Temps& temps, Affichage& affichage);

};