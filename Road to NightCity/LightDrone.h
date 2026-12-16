#pragma once
#include "Enemy.h"
#include "Affichage.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include "Projectile.h"
class LightDrone :
    public Enemy
{
public:
    LightDrone(std::string LightDrone, int lightdronelife = 1, int lightdronedamage = 1, int lightdronemaxlife = 1, float lightdronewide = 100.0f, float lightdroneheight = 100.0f, float lightdronepositionx = 800, float lightdronepositiony = 200);
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseLightDrone = 60.0f;

    int vitesseLightDroneProjectile = 300;
    SDL_FRect LightDroneprojectile = projectile;
    
    void LightDroneMovement(Temps& temps, Affichage& affichage);
    void LightDroneprojectile(Temps& temps, Affichage& affichage);
};

