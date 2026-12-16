#pragma once
#include "Enemy.h"
#include "Affichage.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include "Projectile.h"
class HeavyDrone :
    public Enemy
{
public:
    HeavyDrone(std::string HeavyDrone, int heavydronelife = 2, int heavydronedamage = 2, int heavydronemaxlife = 2, float heavydronewide = 100.0f, float heavydroneheight = 100.0f, float heavydronepositionx = 800, float heavydronepositiony = 200);
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseHeavyDrone = 30.0f;

    int vitesseHeavyDroneProjectile = 300;
    SDL_FRect HeavyDroneprojectile = projectile;

    void HeavyDroneMovement(Temps& temps, Affichage& affichage);
    void HeavyDroneprojectile(Temps& temps, Affichage& affichage);
};

