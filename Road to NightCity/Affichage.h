#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <vector>
#include "temps.h"
#include "Player.h"
#include "Enemy.h"

class Affichage
{
public:
	Affichage(Player& p, std::vector<Enemy*>& e)
		: player(p), enemies(e)
	{
	}

	int largeur = 800;
	int hauteur = 400;
	float largeurCouche = 800.0f;
	float hauteurCouche = 400.0f;

	float vitessesky = 0.1f;
	float vitessefarB = 0.35f;
	float vitessemid = 0.5f;
	float vitesserooftops = 1.0f;

	// Player et ennemis
	Player& player;
	std::vector<Enemy*>& enemies;

	SDL_FRect sky = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect farB = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect midB = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect rooftops = { 0.0f, 0.0f, largeurCouche, hauteurCouche };

	SDL_FRect depart{ 0.0f, 0.0f, 128.0f, 128.0f };
	SDL_FRect Drone = depart;
	SDL_FRect Ennemy1{ 0.0f, 0.0f, 100.0f, 100.0f };
	SDL_FRect rectLightDrone = Ennemy1;
	SDL_FRect Ennemy2{ 0.0f, 0.0f, 150.0f, 150.0f };
	SDL_FRect rectHeavyDrone = Ennemy2;
	SDL_FRect Ennemy3{ 0.0f, 0.0f, 200.0f, 200.0f };
	SDL_FRect rectNavi = Ennemy3;
	SDL_FRect Ennemy4{ 0.0f, 0.0f, 250.0f, 250.0f };
	SDL_FRect rectBoss = Ennemy4;

	SDL_FRect Droneframesidle[11] = {
		{ 0.0f, 390.0f, 98.0f, 90.0f }, { 98.0f, 390.0f, 98.0f, 90.0f },
		{ 196.0f, 390.0f, 98.0f, 90.0f }, { 294.0f, 390.0f, 98.0f, 90.0f },
		{ 392.0f, 390.0f, 98.0f, 90.0f }, { 490.0f, 390.0f, 98.0f, 90.0f },
		{ 392.0f, 390.0f, 98.0f, 90.0f }, { 294.0f, 390.0f, 98.0f, 90.0f },
		{ 196.0f, 390.0f, 98.0f, 90.0f }, { 98.0f, 390.0f, 98.0f, 90.0f },
		{ 0.0f, 390.0f, 98.0f, 90.0f }
	};

	SDL_FRect DroneframesAttack[15] = {
		{ 0.0f, 0.0f, 98.0f, 90.0f }, { 98.0f, 0.0f, 98.0f, 90.0f },
		{ 196.0f, 0.0f, 98.0f, 90.0f }, { 294.0f, 0.0f, 98.0f, 90.0f },
		{ 392.0f, 0.0f, 98.0f, 90.0f }, { 490.0f, 0.0f, 98.0f, 90.0f },
		{ 588.0f, 0.0f, 98.0f, 90.0f }, { 686.0f, 0.0f, 98.0f, 90.0f },
		{ 588.0f, 0.0f, 98.0f, 90.0f }, { 490.0f, 0.0f, 98.0f, 90.0f },
		{ 392.0f, 0.0f, 98.0f, 90.0f }, { 294.0f, 0.0f, 98.0f, 90.0f },
		{ 196.0f, 0.0f, 98.0f, 90.0f }, { 98.0f, 0.0f, 98.0f, 90.0f },
		{ 0.0f, 0.0f, 98.0f, 90.0f }
	};

	SDL_FRect Projectileframes[1] = {
		{ 784.0f, 0.0f, 98.0f, 90.0f }
	};

	SDL_Window* window = nullptr;
	SDL_Renderer* rendu = nullptr;
	SDL_Surface* spriteSheetDrone = nullptr;

	SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);
	bool drawEntities();
	bool deplacementaffichage(Temps& temps);
	bool deplacementParralaxe(Temps& temps);
	bool affichage();
	bool texture();
	void init();

	SDL_Texture* imagesky = nullptr;
	SDL_Texture* imagefarB = nullptr;
	SDL_Texture* imagemidB = nullptr;
	SDL_Texture* imagerooftops = nullptr;
	SDL_Texture* imageDrone = nullptr;
	SDL_Texture* imageprojectile = nullptr;
	SDL_Texture* imageLightDrone = nullptr;
	SDL_Texture* imageHeavyDrone = nullptr;
	SDL_Texture* imageNavi = nullptr;
	SDL_Texture* imageBoss = nullptr;
};