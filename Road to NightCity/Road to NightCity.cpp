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
#include <unordered_map>

static bool verifierCollision(const SDL_FRect& a, const SDL_FRect& b) {
	return (a.x < b.x + b.w &&
		a.x + a.w > b.x &&
		a.y < b.y + b.h &&
		a.y + a.h > b.y);
}

static void deplacerEnnemis(std::vector<Enemy*>& enemies, float vitesse, float deltaTime) {
	// Garde la partie décimale de la position X de chaque ennemi
	static std::unordered_map<Enemy*, float> posXExacte;

	for (int i = 0; i < static_cast<int>(enemies.size()); ) {
		Enemy* enemy = enemies[i];

		if (enemy == nullptr) {
			enemies.erase(enemies.begin() + i);
			continue;
		}

		// Initialise la position exacte la première fois
		if (posXExacte.find(enemy) == posXExacte.end()) {
			posXExacte[enemy] = static_cast<float>(enemy->GetPositionX());
		}

		// Déplace en float (sans perte de décimales)
		posXExacte[enemy] -= vitesse * deltaTime;
		enemy->SetPositionX(static_cast<int>(posXExacte[enemy]));

		if (posXExacte[enemy] + enemy->GetWide() < 0.0f) {
			posXExacte.erase(enemy);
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
	Player player(0, 1, 20, 128.0f, 128.0f, 100.0f, 150.0f);
	player.SetLife(20);
	Level level;
	level.loadLevel(1);
	Affichage affichage(player, level.enemies);
	affichage.init();

	if (!affichage.window || !affichage.rendu) {
		std::cerr << "Erreur critique lors de l'initialisation de SDL : " << SDL_GetError() << '\n';
		return 1;
	}

	auto dessinerCouche = [&](SDL_Texture* image, const SDL_FRect& rectangle) {
		if (!image) return;
		for (int decalage = -1; decalage <= 1; ++decalage) {
			SDL_FRect copie = rectangle;
			copie.x += decalage * rectangle.w;
			SDL_RenderTexture(affichage.rendu, image, nullptr, &copie);
		}
		};

	// Déplace, affiche et gère la collision des projectiles ennemis
	auto gererProjectilesEnnemis = [&](std::vector<Projectile*>& projectiles, int degats, float taille, float deltaTime) {
		for (int i = 0; i < static_cast<int>(projectiles.size()); ) {
			Projectile* p = projectiles[i];

			if (p == nullptr) {
				projectiles.erase(projectiles.begin() + i);
				continue;
			}

			// Déplacement du projectile ennemi vers la gauche
			p->projectileX -= 300.0f * deltaTime;

			SDL_FRect rectProj{ p->projectileX, p->projectileY, taille, taille };

			// Affichage
			if (affichage.imageprojectile) {
				SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, nullptr, &rectProj);
			}

			SDL_FRect rectPlayer{
	static_cast<float>(player.GetPositionX()),
	static_cast<float>(player.GetPositionY()),
	player.GetWide(),
	player.GetHeight()
			};

			// Suppression si collision avec le joueur ou sortie d'écran
			if (verifierCollision(rectProj, rectPlayer)) {
				int degatsReels = (degats > 0) ? degats : 1; // Evite 0 degat si non initialise
				player.SetLife(player.GetLife() - degatsReels);
				std::cout << "Joueur touche ! Degats : " << degatsReels << " | Vie restante : " << player.GetLife() << '\n';
				delete p;
				projectiles.erase(projectiles.begin() + i);
			}
			else if (p->projectileX + taille < 0.0f) {
				delete p;
				projectiles.erase(projectiles.begin() + i);
			}
			else {
				i++;
			}
		}
		};

	int score = 0;

	// --- TIMERS ---
	float timerTirEnnemi = 0.0f;
	const float delaiTirEnnemi = 5.0f; // 5 secondes entre chaque salve ennemie

	float cooldownTirJoueur = 0.0f;
	const float delaiTirJoueur = 0.25f; // 0.25s entre deux tirs en maintenant Espace
	bool espaceDejaAppuye = false;

	while (event.actif) 
	{
		temps.update();
		player.touchesdeplacement();
		event.handlingevent(temps);
		affichage.deplacementaffichage(temps);
		player.deplacerDrone(temps, affichage);
		player.SetPositionX(static_cast<int>(affichage.Drone.x));
		player.SetPositionY(static_cast<int>(affichage.Drone.y));
		deplacerEnnemis(level.enemies, 40.0f, temps.deltaTemps);
		if (player.GetLife() <= 0) {
			std::cout << "GAME OVER ! Score final : " << score << '\n';
			event.actif = false;
		}

		// --- 1. TIR DU JOUEUR (touche ESPACE) ---
		if (cooldownTirJoueur > 0.0f) {
			cooldownTirJoueur -= temps.deltaTemps;
		}
		const bool* etatClavier = SDL_GetKeyboardState(nullptr);
		bool appuiEspace = etatClavier[SDL_SCANCODE_SPACE];

		if (appuiEspace && (!espaceDejaAppuye || cooldownTirJoueur <= 0.0f)) {
			Projectile* nouveauProj = new Projectile();
			nouveauProj->projectileX = affichage.Drone.x + affichage.Drone.w;
			nouveauProj->projectileY = affichage.Drone.y + (affichage.Drone.h / 2.0f) - 8.0f;
			player.playerProjectiles.push_back(nouveauProj);
			cooldownTirJoueur = delaiTirJoueur;
		}
		espaceDejaAppuye = appuiEspace;

		// --- 2. TIMER TIR ENNEMI (toutes les 5 secondes) ---
		timerTirEnnemi += temps.deltaTemps;
		bool ennemiDoitTirer = false;
		if (timerTirEnnemi >= delaiTirEnnemi) {
			ennemiDoitTirer = true;
			timerTirEnnemi = 0.0f;
		}

		// --- RENDU FOND ---
		SDL_SetRenderDrawColor(affichage.rendu, 0, 0, 0, 255);
		SDL_RenderClear(affichage.rendu);

		dessinerCouche(affichage.imagesky, affichage.sky);
		dessinerCouche(affichage.imagefarB, affichage.farB);
		dessinerCouche(affichage.imagemidB, affichage.midB);
		dessinerCouche(affichage.imagerooftops, affichage.rooftops);

		affichage.drawEntities();

		// --- 3. ENNEMIS & PROJECTILES ENNEMIS ---
		for (Enemy* enemy : level.enemies) {
			if (enemy == nullptr) continue;

			if (LightDrone* ld = dynamic_cast<LightDrone*>(enemy)) {
				if (ennemiDoitTirer) {
					Projectile* p = new Projectile();
					p->projectileX = static_cast<float>(ld->GetPositionX());
					p->projectileY = static_cast<float>(ld->GetPositionY()) + (ld->GetHeight() / 2.0f) - 8.0f;
					ld->lightdroneprojectiles.push_back(p);
				}
				gererProjectilesEnnemis(ld->lightdroneprojectiles, ld->GetDamage(), 48.0f, temps.deltaTemps);
			}
			else if (HeavyDrone* hd = dynamic_cast<HeavyDrone*>(enemy)) {
				if (ennemiDoitTirer) {
					Projectile* p = new Projectile();
					p->projectileX = static_cast<float>(hd->GetPositionX());
					p->projectileY = static_cast<float>(hd->GetPositionY()) + (hd->GetHeight() / 2.0f) - 8.0f;
					hd->heavydroneprojectiles.push_back(p);
				}
				gererProjectilesEnnemis(hd->heavydroneprojectiles, hd->GetDamage(), 48.0f, temps.deltaTemps);
			}
			else if (Navi* n = dynamic_cast<Navi*>(enemy)) {
				if (ennemiDoitTirer) {
					Projectile* p = new Projectile();
					p->projectileX = static_cast<float>(n->GetPositionX());
					p->projectileY = static_cast<float>(n->GetPositionY()) + (n->GetHeight() / 2.0f) - 8.0f;
					n->naviprojectiles.push_back(p);
				}
				gererProjectilesEnnemis(n->naviprojectiles, n->GetDamage(), 48.0f, temps.deltaTemps);
			}
			else if (Boss* b = dynamic_cast<Boss*>(enemy)) {
				bool phase2 = (b->GetLife() <= 10);
				if (ennemiDoitTirer) {
					Projectile* p = new Projectile();
					p->projectileX = static_cast<float>(b->GetPositionX());
					p->projectileY = static_cast<float>(b->GetPositionY()) + (b->GetHeight() / 2.0f) - (phase2 ? 16.0f : 8.0f);
					b->bossprojectiles.push_back(p);
				}
				gererProjectilesEnnemis(
					b->bossprojectiles,
					phase2 ? b->GetDamage() * 2 : b->GetDamage(),
					phase2 ? 96.0f : 48.0f,
					temps.deltaTemps
				);
			}
		}

		// --- 4. DÉPLACEMENT, AFFICHAGE & COLLISIONS DES PROJECTILES DU JOUEUR ---
		for (int i = 0; i < static_cast<int>(player.playerProjectiles.size()); ) {
			Projectile* p = player.playerProjectiles[i];
			if (p == nullptr) {
				player.playerProjectiles.erase(player.playerProjectiles.begin() + i);
				continue;
			}

			// Déplacement du projectile joueur vers la droite
			p->projectileX += 500.0f * temps.deltaTemps;

			SDL_FRect rectProj{ p->projectileX, p->projectileY, 48.0f, 48.0f };

			// Affichage
			if (affichage.imageprojectile) {
				SDL_RenderTexture(affichage.rendu, affichage.imageprojectile, nullptr, &rectProj);
			}

			bool aTouche = false;
			for (int j = 0; j < static_cast<int>(level.enemies.size()); ) {
				Enemy* enemy = level.enemies[j];
				if (enemy == nullptr) {
					level.enemies.erase(level.enemies.begin() + j);
					continue;
				}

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
						if (dynamic_cast<LightDrone*>(enemy)) score += 100;
						else if (dynamic_cast<Navi*>(enemy)) score += 200;
						else if (dynamic_cast<HeavyDrone*>(enemy)) score += 300;
						else if (dynamic_cast<Boss*>(enemy)) score += 1000;

						std::cout << "Ennemi detruit ! Score : " << score << '\n';
						delete enemy;
						level.enemies.erase(level.enemies.begin() + j);
					}
					break;
				}
				else {
					j++;
				}
			}

			// Suppression si touché ou sorti de l'écran à droite
			if (aTouche || p->projectileX > static_cast<float>(affichage.largeur)) {
				delete p;
				player.playerProjectiles.erase(player.playerProjectiles.begin() + i);
			}
			else {
				i++;
			}
		}

		// --- 5. AFFICHAGE DU SCORE ---
		std::string texteScore = "Score : " + std::to_string(score);
		float posXScore = static_cast<float>(affichage.largeur) - (texteScore.length() * 8.0f) - 20.0f;
		float posYScore = 20.0f;

		std::string texteVie = "Vie : " + std::to_string(player.GetLife());
		SDL_SetRenderDrawColor(affichage.rendu, 255, 100, 100, 255);
		SDL_RenderDebugText(affichage.rendu, 20.0f, 20.0f, texteVie.c_str());

		SDL_SetRenderDrawColor(affichage.rendu, 255, 255, 255, 255);
		SDL_RenderDebugText(affichage.rendu, posXScore, posYScore, texteScore.c_str());
		SDL_RenderPresent(affichage.rendu);
	}

	if (affichage.imagesky) SDL_DestroyTexture(affichage.imagesky);
	if (affichage.imagefarB) SDL_DestroyTexture(affichage.imagefarB);
	if (affichage.imagemidB) SDL_DestroyTexture(affichage.imagemidB);
	if (affichage.imagerooftops) SDL_DestroyTexture(affichage.imagerooftops);
	if (affichage.imageDrone) SDL_DestroyTexture(affichage.imageDrone);
	if (affichage.imageLightDrone) SDL_DestroyTexture(affichage.imageLightDrone);
	if (affichage.imageHeavyDrone) SDL_DestroyTexture(affichage.imageHeavyDrone);
	if (affichage.imageNavi) SDL_DestroyTexture(affichage.imageNavi);
	if (affichage.imageBoss) SDL_DestroyTexture(affichage.imageBoss);
	if (affichage.imageprojectile) SDL_DestroyTexture(affichage.imageprojectile);

	SDL_DestroyRenderer(affichage.rendu);
	SDL_DestroyWindow(affichage.window);
	SDL_Quit();
	return 0;
}