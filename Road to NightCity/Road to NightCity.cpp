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
#include "Level.h"
#include "LightDrone.h"
#include "HeavyDrone.h"
#include "Navi.h"
#include "Boss.h"
#include <vector>
int main(int, char**)
{
	Event event;
	Temps temps;
	Player player(0, 1, 3, 128.0f, 128.0f, 100.0f, 150.0f);
	Level level;
	level.loadLevel(1);
	Affichage affichage(player, level.enemies);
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
		
		SDL_RenderTexture(affichage.rendu, affichage.imageLightDrone, nullptr, &affichage.rectLightDrone);

		SDL_RenderTexture(affichage.rendu, affichage.imageHeavyDrone, nullptr, &affichage.rectHeavyDrone);

		SDL_RenderTexture(affichage.rendu, affichage.imageNavi, nullptr, &affichage.rectNavi);

		SDL_RenderTexture(affichage.rendu, affichage.imageBoss, nullptr, &affichage.rectBoss);


		for (Enemy* enemy : level.enemies) {
			if (LightDrone* ld = dynamic_cast<LightDrone*>(enemy)) {
				ld->LightDroneprojectile(temps, affichage);
				for (Projectile* p : ld->lightdroneprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
			else if (HeavyDrone* hd = dynamic_cast<HeavyDrone*>(enemy)) {
				hd->HeavyDroneprojectile(temps, affichage);
				for (Projectile* p : hd->heavydroneprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
			else if (Navi* n = dynamic_cast<Navi*>(enemy)) {
				n->Naviprojectile(temps, affichage);
				for (Projectile* p : n->naviprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
			else if (Boss* b = dynamic_cast<Boss*>(enemy)) {
				b->Bossprojectile(temps, affichage);
				for (Projectile* p : b->bossprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
		}
		SDL_RenderPresent(affichage.rendu);
	}

	// Nettoyage final (avec l'ajout de la texture du projectile)
	SDL_DestroyTexture(affichage.imagesky);
	SDL_DestroyTexture(affichage.imagefarB);
	SDL_DestroyTexture(affichage.imagemidB);
	SDL_DestroyTexture(affichage.imagerooftops);
	SDL_DestroyTexture(affichage.imageDrone);
	SDL_DestroyTexture(affichage.imageprojectile); // <-- Ajouté ici
	SDL_DestroyRenderer(affichage.rendu);
	SDL_DestroyWindow(affichage.window);
	SDL_Quit();
	return 0;
}