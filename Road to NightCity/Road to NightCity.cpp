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
#include "Projectile.h"

int main(int, char**)
{
	Event event;
	Temps temps;
	Player player(0, 1, 3, 128.0f, 128.0f, 100.0f, 150.0f);
	LightDrone lightDrone(0, 1, 3, 128.0f, 128.0f, 800.0f, 200.0f);
	HeavyDrone heavyDrone(0, 2, 5, 150.0f, 150.0f, 800.0f, 200.0f);
	Boss boss(0, 3, 10, 200.0f, 200.0f, 800.0f, 200.0f);
	Affichage affichage(player, lightDrone, heavyDrone, boss);
	Projectile projectile;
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
		event.handlingevent(temps);
		affichage.deplacementaffichage(temps);
		player.deplacerDrone(temps, affichage);

		// Fond noir opaque (alpha à 255 au lieu de 0)
		SDL_SetRenderDrawColor(affichage.rendu, 0, 0, 0, 255);
		SDL_RenderClear(affichage.rendu);

		dessinerCouche(affichage.imagesky, affichage.sky);
		dessinerCouche(affichage.imagefarB, affichage.farB);
		dessinerCouche(affichage.imagemidB, affichage.midB);
		dessinerCouche(affichage.imagerooftops, affichage.rooftops);

		SDL_RenderTexture(affichage.rendu, affichage.imageDrone, &affichage.Droneframesidle[event.frameActuelle], &affichage.Drone);
		//SDL_RenderTexture(affichage.rendu, affichage.Imageprojectile, &affichage.Projectileframes[0], &entity.projectile);
		SDL_RenderPresent(affichage.rendu);
	}

	// Nettoyage final (avec l'ajout de la texture du projectile)
	SDL_DestroyTexture(affichage.imagesky);
	SDL_DestroyTexture(affichage.imagefarB);
	SDL_DestroyTexture(affichage.imagemidB);
	SDL_DestroyTexture(affichage.imagerooftops);
	SDL_DestroyTexture(affichage.imageDrone);
	SDL_DestroyTexture(affichage.Imageprojectile); // <-- Ajouté ici
	SDL_DestroyRenderer(affichage.rendu);
	SDL_DestroyWindow(affichage.window);
	SDL_Quit();
	return 0;
}