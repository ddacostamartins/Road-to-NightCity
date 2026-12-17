#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "temps.h"
#include "Player.h"
#include "LightDrone.h"
#include "HeavyDrone.h"
#include "Boss.h"

class Affichage
{
public:
	Affichage(Player& p, LightDrone& ld, HeavyDrone& hd, Boss& b)
		: player(p), lightDrone(ld), heavyDrone(hd), boss(b)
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

	// Player
	Player& player;
	const SDL_FRect depart{ player.GetPositionX(), player.GetPositionY(), 128.0f, 128.0f };
	SDL_FRect Drone = depart;

	// LightDrone
	LightDrone& lightDrone;
	const SDL_FRect Ennemy1{ lightDrone.GetPositionX(), lightDrone.GetPositionY(), 100.0f, 100.0f };
	SDL_FRect rectLightDrone = Ennemy1;

	// HeavyDrone
	HeavyDrone& heavyDrone;
	const SDL_FRect Ennemy2{ heavyDrone.GetPositionX(), heavyDrone.GetPositionY(), 150.0f, 150.0f };
	SDL_FRect rectHeavyDrone = Ennemy2;

	// Boss
	Boss& boss;
	const SDL_FRect rectBossInit{ boss.GetPositionX(), boss.GetPositionY(), 200.0f, 200.0f };
	SDL_FRect Navi = rectBossInit;

	SDL_FRect sky = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect farB = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect midB = { 0.0f, 0.0f, largeurCouche, hauteurCouche };
	SDL_FRect rooftops = { 0.0f, 0.0f, largeurCouche, hauteurCouche };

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
	SDL_Surface* spriteSheetDrone = IMG_Load("Drone.png");

	SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom);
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
	SDL_Texture* Imageprojectile = nullptr;
};