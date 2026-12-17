#include "Event.h"
#include "Affichage.h"

void Event::handlingevent(Temps& temps) { // Reçoit le temps par référence
	SDL_Event events;
	while (SDL_PollEvent(&events)) {
		if (events.type == SDL_EVENT_QUIT) {
			actif = false;
		}
		if (events.type == SDL_EVENT_KEY_DOWN && !events.key.repeat) {
			switch (events.key.scancode) {
			case SDL_SCANCODE_ESCAPE:
				actif = false;
				break;
			default:
				break;
			}
		}
		if (events.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
			if (events.button.button == SDL_BUTTON_LEFT) {
				// À réactiver une fois que handlingevent recevra Affichage&, Player& et Projectile& en paramètres :
				// if (!SDL_ConvertEventToRenderCoordinates(affichage.rendu, &events)) {
				//     SDL_Log("Erreur lors de la conversion des coordonnées de l'événement : %s", SDL_GetError());
				// }
				// player.deplacerPlayerprojectile(temps, affichage, projectile);
			}
		}
	}

	timerAnim += temps.deltaTemps;
	if (timerAnim >= vitesseAnim) {
		timerAnim = 0;
		frameActuelle = (frameActuelle + 1) % 11;
	}
}