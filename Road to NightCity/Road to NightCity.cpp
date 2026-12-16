#include "Affichage.h"
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <array>
#include <iostream>
#include "Event.h"
#include "temps.h"
#include "Deplacement.h"
#include "Entity.h"
#include "Level.h"

int main(int, char**)
{
	Event event;
	Temps temps;
	Player player(3);
	Level level;
	level.loadLevel(0);
	Affichage affichage(player, level.enemies);
	
	affichage.init();

	auto dessinerCouche = [&](SDL_Texture* image, const SDL_FRect& rectangle) {
		for (int decalage = -1; decalage <= 1; ++decalage) {
			SDL_FRect copie = rectangle;
			copie.x += decalage * rectangle.w;
			SDL_RenderTexture(affichage.rendu, image, nullptr, &copie);
		}
		};

	while (event.actif) {
		temps.update();
		player.touchesdeplacement();
		//player.touchestire();
		event.handlingevent(temps);
		affichage.deplacementaffichage(temps);
		player.deplacerDrone(temps, affichage);

		SDL_SetRenderDrawColor(affichage.rendu, 0, 0, 0, 0);
		SDL_RenderClear(affichage.rendu);

		dessinerCouche(affichage.imagesky, affichage.sky);
		dessinerCouche(affichage.imagefarB, affichage.farB);
		dessinerCouche(affichage.imagemidB, affichage.midB);
		dessinerCouche(affichage.imagerooftops, affichage.rooftops);

		SDL_RenderTexture(affichage.rendu, affichage.imageDrone, &affichage.Droneframesidle[event.frameActuelle], &affichage.Drone);
		SDL_RenderTexture(affichage.rendu, affichage.Imageprojectile, &affichage.Projectileframes[0], &entity.projectile);
		SDL_RenderPresent(affichage.rendu);
	}

	// Nettoyage final
	SDL_DestroyTexture(affichage.imagesky);
	SDL_DestroyTexture(affichage.imagefarB);
	SDL_DestroyTexture(affichage.imagemidB);
	SDL_DestroyTexture(affichage.imagerooftops);
	SDL_DestroyTexture(affichage.imageDrone);
	SDL_DestroyRenderer(affichage.rendu);
	SDL_DestroyWindow(affichage.window);
	SDL_Quit();
	return 0;
}