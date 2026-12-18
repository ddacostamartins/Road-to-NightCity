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
bool verifierCollision(const SDL_FRect& a, const SDL_FRect& b) {
	return (a.x < b.x + b.w &&
		a.x + a.w > b.x &&
		a.y < b.y + b.h &&
		a.y + a.h > b.y);
}

void deplacerEnnemisVersGauche(std::vector<Enemy*>& enemies, float vitesse, float deltaTime) {
	for (int i = 0; i < static_cast<int>(enemies.size()); ) {
		Enemy* enemy = enemies[i];

		// Deplace l'ennemi vers la gauche
		float nouvelleX = static_cast<float>(enemy->GetPositionX()) - vitesse * deltaTime;
		enemy->SetPositionX(static_cast<int>(nouvelleX));

		// Optionnel : si l'ennemi sort completement a gauche de l'ecran, on le supprime
		if (nouvelleX + enemy->GetWide() < 0.0f) {
			delete enemy;
			enemies.erase(enemies.begin() + i);
		}
		else {
			i++;
		}
	}
}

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

	
	int score = 0;

	while (event.actif) {
		temps.update();
		player.touchesdeplacement();
		event.handlingevent(temps);
		affichage.deplacementaffichage(temps);
		player.deplacerDrone(temps, affichage);
		deplacerEnnemisVersGauche(level.enemies, 100.0f, temps.deltaTemps);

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

		auto gererProjectilesEnnemis = [&](std::vector<Projectile*>& projectiles, int degats) {
			for (int i = 0; i < static_cast<int>(projectiles.size()); ) {
				Projectile* p = projectiles[i];
				SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };

				if (verifierCollision(rectProj, affichage.Drone)) {
					player.SetLife(player.GetLife() - degats);
					delete p;
					projectiles.erase(projectiles.begin() + i);
				}
				else {
					i++;
				}
			}
			};

		for (Enemy* enemy : level.enemies) {
			if (LightDrone* ld = dynamic_cast<LightDrone*>(enemy)) {
				gererProjectilesEnnemis(ld->lightdroneprojectiles, ld->GetDamage());
				ld->LightDroneprojectile(temps, affichage);
				for (Projectile* p : ld->lightdroneprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);

				}
			}
			else if (HeavyDrone* hd = dynamic_cast<HeavyDrone*>(enemy)) {
				gererProjectilesEnnemis(hd->heavydroneprojectiles, hd->GetDamage());
				hd->HeavyDroneprojectile(temps, affichage);
				for (Projectile* p : hd->heavydroneprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
			else if (Navi* n = dynamic_cast<Navi*>(enemy)) {
				gererProjectilesEnnemis(n->naviprojectiles, n->GetDamage());
				n->Naviprojectile(temps, affichage);
				for (Projectile* p : n->naviprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
			}
			else if (Boss* b = dynamic_cast<Boss*>(enemy)) {
				//Phase 2
				if (b->GetLife() <= 10) {
					gererProjectilesEnnemis(b->bossprojectiles, b->GetDamage()*2);
					b->Bossprojectile(temps, affichage);
					for (Projectile* p : b->bossprojectiles) {
						SDL_FRect rectProj{ p->projectileX, p->projectileY, 32.0f, 32.0f };
						SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
					}
				}
				else{
				gererProjectilesEnnemis(b->bossprojectiles, b->GetDamage());
				b->Bossprojectile(temps, affichage);
				for (Projectile* p : b->bossprojectiles) {
					SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
					SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, &affichage.Projectileframes[0], &rectProj);
				}
				}
			}
		}
		for (int i = 0; i < static_cast<int>(player.playerProjectiles.size()); ) {
			Projectile* p = player.playerProjectiles[i];
			SDL_FRect rectProj{ p->projectileX, p->projectileY, 16.0f, 16.0f };
			bool aTouche = false;

			for (int j = 0; j < static_cast<int>(level.enemies.size()); ) {
				Enemy* enemy = level.enemies[j];
				SDL_FRect rectEnemy{
					static_cast<float>(enemy->GetPositionX()),
					static_cast<float>(enemy->GetPositionY()),
					enemy->GetWide(),
					enemy->GetHeight()
				};

				if (verifierCollision(rectProj, rectEnemy)) {
					enemy->SetLife(enemy->GetLife() - player.GetDamage());
					aTouche = true;

					if (enemy->GetLife() <= 0) {
						// Donne des points selon le type d'ennemi
						if (dynamic_cast<LightDrone*>(enemy)) {
							score += 100;
						}
						else if (dynamic_cast<Navi*>(enemy)) {
							score += 200;
						}
						else if (dynamic_cast<HeavyDrone*>(enemy)) {
							score += 300;
						}
						else if (dynamic_cast<Boss*>(enemy)) {
							score += 1000;
						}

						std::cout << "Ennemi detruit ! Score : " << score << '\n';

						// Fait disparaitre l'ennemi
						delete enemy;
						level.enemies.erase(level.enemies.begin() + j);
					}
				}
				else {
					j++;
				}
			}

			if (aTouche) {
				delete p;
				player.playerProjectiles.erase(player.playerProjectiles.begin() + i);
			}
			else {
				i++;
			}
		}
		std::string texteScore = "Score : " + std::to_string(score);

		// Calcule la position en haut a droite (en SDL3, chaque caractere fait ~8px de large)
		float posXScore = static_cast<float>(affichage.largeur) - (texteScore.length() * 8.0f) - 20.0f;
		float posYScore = 20.0f;

		// Texte en blanc opaque
		SDL_SetRenderDrawColor(affichage.rendu, 255, 255, 255, 255);
		SDL_RenderDebugText(affichage.rendu, posXScore, posYScore, texteScore.c_str());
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