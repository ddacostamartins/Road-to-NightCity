#pragma once
#include "Entity.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include "Event.h"
#include "Affichage.h"
#include "temps.h"
#include "Deplacement.h"
#include "Projectile.h"
class Player :
	public Entity
{
public:
	Player(int playerlife, int playerdamage = 1, int playermaxlife = 3, float playerwide = 128.0f, float playerheight = 128.0f, float positionx = 100.0f, float positiony = 150.0f);


	float dx = 0.0f;
	float dy = 0.0f;
	float vitesseDrone = 120.0f;
	float margeDrone = 100.0f;

	int vitessePlayerProjectile = 300;
	SDL_FRect playerprojectile = projectile;

	void touchesdeplacement();
	//void touchestire();
	void deplacerDrone(Temps& temps, Affichage& affichage);
	void deplacerPlayerprojectile(Temps& temps, Affichage& affichage);
};
//Fonctions a modifier : movement
