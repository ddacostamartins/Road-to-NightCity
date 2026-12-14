#include "Event.h"

void Event::handlingevent(Temps& temps) { // Reçoit le temps par référence
	// NE PAS faire "Temps temps;" ici !

	SDL_Event events;
	while (SDL_PollEvent(&events)) {
		if (events.type == SDL_EVENT_QUIT) {
			actif = false;
		}
		if (events.type == SDL_EVENT_KEY_DOWN && !events.key.repeat) {
			switch (events.key.scancode) {
			case SDL_SCANCODE_RIGHT:
				retournementDrone = SDL_FLIP_NONE;
				break;
			case SDL_SCANCODE_LEFT:
				retournementDrone = SDL_FLIP_HORIZONTAL;
				break;
			case SDL_SCANCODE_ESCAPE:
				actif = false;
				break;
			default:
				break;
			}
		}
	}
	
	// Maintenant deltaTemps va fonctionner car l'objet "temps" persiste entre les frames !
	timerAnim += temps.deltaTemps;
	if (timerAnim >= vitesseAnim) {
		timerAnim = 0;
		frameActuelle = (frameActuelle + 1) % 11;
	}

	const bool* touches = SDL_GetKeyboardState(nullptr);
	dx = static_cast<float>(touches[SDL_SCANCODE_LEFT]) - static_cast<float>(touches[SDL_SCANCODE_RIGHT]);
	dy = static_cast<float>(touches[SDL_SCANCODE_DOWN]) - static_cast<float>(touches[SDL_SCANCODE_UP]);
}