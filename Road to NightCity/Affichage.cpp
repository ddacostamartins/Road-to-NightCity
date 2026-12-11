#include <SDL3_image/SDL_image.h>
#include <string>
#include <cmath>
#include "Affichage.h"
#include "Event.h"
#include <iostream>
#include "temps.h"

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
	return true;
}

bool Affichage::deplacementaffichage(Event event, const Temps& temps) {
	carre.x -= event.dx * vitesseDrone * temps.deltaTemps;
	carre.x = std::clamp(carre.x, depart.x - margeDrone, depart.x + margeDrone);
	carre.y += event.dy * vitesseDrone * temps.deltaTemps;
	carre.y = std::clamp(carre.y, 0.0f, static_cast<float>(hauteur) - carre.h);

	if (event.dx != 0.0f) {
		sky.x = std::fmod(sky.x + event.dx * vitesseDrone * temps.deltaTemps * vitessesky, sky.w);
		farB.x = std::fmod(farB.x + event.dx * vitesseDrone * temps.deltaTemps * vitessefarB, farB.w);
		midB.x = std::fmod(midB.x + event.dx * vitesseDrone * temps.deltaTemps * vitessemid, midB.w);
		rooftops.x = std::fmod(rooftops.x + event.dx * vitesseDrone * temps.deltaTemps * vitesserooftops, rooftops.w);
	}
	return true;
}