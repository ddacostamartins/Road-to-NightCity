#pragma once
#include "Enemy.h"
#include "Affichage.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include "Projectile.h"
#include <vector>
class Navi : public Enemy
{
public:
    Navi(int navilife = 4, int navidamage = 2, int navimaxlife = 4, float naviwide = 100.0f, float naviheight = 100.0f, float navipositionx = 800, float navipositiony = 200);
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseNavi = 20.0f;

    int vitesseNaviProjectile = 300;
    SDL_FRect naviprojectileRect{ 0.0f, 0.0f, 16.0f, 16.0f };
    std::vector<Projectile*> naviprojectiles;
    void NaviMovement(Temps& temps, Affichage& affichage);
    void Naviprojectile(Temps& temps, Affichage& affichage);
    int Timetoshoot(int startingcount);
};