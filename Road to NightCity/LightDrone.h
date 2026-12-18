#pragma once
#include "Enemy.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include <vector>
class Affichage; // Déclaration anticipée pour éviter l'inclusion circulaire

class LightDrone : public Enemy
{
public:
	LightDrone(int lightdronelife, int lightdronedamage = 1, int lightdronemaxlife = 3, float lightdronewide = 128.0f, float lightdroneheight = 128.0f, float lightdronepositionx = 800.0f, float lightdronepositiony = 200.0f);

	float dx = -100.0f;
	float dy = 0.0f;
	float vitesseLightDrone = 60.0f;

	std::vector<Projectile*> lightdroneprojectiles;

	int vitesseLightDroneProjectile = 300;

	void LightDroneMovement(Temps& temps, Affichage& affichage);
	void LightDroneprojectile(Temps& temps, Affichage& affichage);
	void GetHit(Affichage& affichage);
	int Timetoshoot(int startingcount);
};