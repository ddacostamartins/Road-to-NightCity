#pragma once
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL.h>
#include <algorithm>
#include "temps.h"

class Event
{
public:
	SDL_FlipMode retournementDrone;
	bool actif = true;

	int frameActuelle = 0;
	float timerAnim = 0.0f;
	float vitesseAnim = 0.1f;

	float dx = 0.0f;
	float dy = 0.0f;

	void handlingevent(Temps& temps);
	//bool timeinit();
};

