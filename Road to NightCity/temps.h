#pragma once
#include <SDL3/SDL_timer.h>
#include <algorithm>

class Temps
{
public:
	Uint64 maintenant = SDL_GetTicksNS();
	Uint64 precedent = maintenant; // Initialisé au même moment pour éviter un gros saut au début
	float deltaTemps = 0.0f;       // Non const pour pouvoir être mis à jour

	void update();
};