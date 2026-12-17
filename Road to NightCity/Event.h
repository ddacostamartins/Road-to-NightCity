#pragma once
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL.h>
#include <algorithm>
#include "temps.h"
#include "Player.h"

class Event
{
public:
	SDL_FlipMode retournementDrone = SDL_FLIP_NONE;
	bool actif = true;

	int frameActuelle = 0;
	float timerAnim = 0.0f;
	float vitesseAnim = 0.1f;

	void handlingevent(Temps& temps);
	//bool timeinit();,
};