#include <SDL3_image/SDL_image.h>
#include <string>
#include <cmath>
#include "Affichage.h"
#include <iostream>
#include "temps.h"
#include "LightDrone.h"
#include "HeavyDrone.h"
#include "Navi.h"
#include "Boss.h"

void Affichage::init() {
	affichage();
	texture();
}

bool Affichage::affichage()
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Erreur lors de l'initialisation de SDL : %s", SDL_GetError());
		return false;
	}

	if (!SDL_CreateWindowAndRenderer("Paysage", largeur, hauteur, 0, &window, &rendu)) {
		SDL_Log("Erreur lors de la création de la fenêtre et du rendu : %s", SDL_GetError());
		SDL_Quit();
		return false;
	}

	return true;
}

SDL_Texture* Affichage::chargerImage(SDL_Renderer* rendu, const char* nom)
{
	const char* base = SDL_GetBasePath();
	if (!base) {
		SDL_Log("Erreur lors de la récupération du chemin de base : %s", SDL_GetError());
		return nullptr;
	}
	const std::string imagePath = std::string(base) + "assets/" + nom;
	SDL_Texture* image = IMG_LoadTexture(rendu, imagePath.c_str());
	if (!image) {
		SDL_Log("Erreur lors du chargement de l'image : %s", SDL_GetError());
		return nullptr;
	}
	return image;
}

bool Affichage::texture()
{
	imagesky = chargerImage(rendu, "sky.png");
	if (!imagesky) {
		SDL_Log("Erreur lors du chargement de l'image du sky");
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imagefarB = chargerImage(rendu, "farB.png");
	if (!imagefarB) {
		SDL_Log("Erreur lors du chargement de l'image des farB");
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imagemidB = chargerImage(rendu, "midB.png");
	if (!imagemidB) {
		SDL_Log("Erreur lors du chargement de l'image de la midB");
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imagerooftops = chargerImage(rendu, "rooftops.png");
	if (!imagerooftops) {
		SDL_Log("Erreur lors du chargement de l'image de la rooftops");
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageDrone = chargerImage(rendu, "Drone.png");
	if (!imageDrone) {
		SDL_Log("Erreur lors du chargement de l'image Drone : %s", SDL_GetError());
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageLightDrone = chargerImage(rendu, "LightDrone.png");
	if (!imageLightDrone) {
		SDL_Log("Erreur lors du chargement de l'image LightDrone : %s", SDL_GetError());
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageHeavyDrone = chargerImage(rendu, "HeavyDrone.png");
	if (!imageHeavyDrone) {
		SDL_Log("Erreur lors du chargement de l'image HeavyDrone : %s", SDL_GetError());
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageNavi = chargerImage(rendu, "Navi.png");
	if (!imageNavi) {
		SDL_Log("Erreur lors du chargement de l'image Navi : %s", SDL_GetError());
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageBoss = chargerImage(rendu, "Boss.png");
	if (!imageBoss) {
		SDL_Log("Erreur lors du chargement de l'image Boss : %s", SDL_GetError());
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}

	imageprojectile = chargerImage(rendu, "ImageDroneProjectile.png");
	if (!imageprojectile) {
		SDL_Log("Erreur lors du chargement de l'image du projectile");
		SDL_DestroyTexture(imagerooftops);
		SDL_DestroyTexture(imagemidB);
		SDL_DestroyTexture(imagefarB);
		SDL_DestroyTexture(imagesky);
		SDL_DestroyRenderer(rendu);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return false;
	}
	return true;
}	

bool Affichage::drawEntities() {
	// 1. Dessine le joueur a sa vraie position
	SDL_FRect playerRect{
		static_cast<float>(player.GetPositionX()),
		static_cast<float>(player.GetPositionY()),
		player.GetWide(),
		player.GetHeight()
	};
	if (imageDrone) {
		SDL_RenderTexture(rendu, imageDrone, &Droneframesidle[0], &playerRect);
	}

	// 2. Dessine chaque ennemi avec SA propre image
	for (auto& enemy : enemies) {
		if (!enemy || !enemy->Alive()) continue;

		SDL_FRect enemyRect{
			static_cast<float>(enemy->GetPositionX()),
			static_cast<float>(enemy->GetPositionY()),
			enemy->GetWide(),
			enemy->GetHeight()
		};

		SDL_Texture* tex = nullptr;
		if (dynamic_cast<LightDrone*>(enemy))      tex = imageLightDrone;
		else if (dynamic_cast<HeavyDrone*>(enemy)) tex = imageHeavyDrone;
		else if (dynamic_cast<Navi*>(enemy))       tex = imageNavi;
		else if (dynamic_cast<Boss*>(enemy))       tex = imageBoss;

		if (tex) {
			SDL_RenderTexture(rendu, tex, nullptr, &enemyRect);
		}
	}
	return true;
}

bool Affichage::deplacementParralaxe(Temps& temps) {
    {
		sky.x = std::fmod(sky.x + (-100) * temps.deltaTemps * vitessesky, sky.w);
		farB.x = std::fmod(farB.x + (-100) * temps.deltaTemps * vitessefarB, farB.w);
		midB.x = std::fmod(midB.x + (-100) * temps.deltaTemps * vitessemid, midB.w);
		rooftops.x = std::fmod(rooftops.x + (-100) * temps.deltaTemps * vitesserooftops, rooftops.w);
	}
	return true;
}

bool Affichage::deplacementaffichage(Temps& temps) {
	deplacementParralaxe(temps);
	return true;
}