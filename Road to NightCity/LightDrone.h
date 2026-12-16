#pragma once
#include "Enemy.h"
#include "Affichage.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
class LightDrone :
    public Enemy
{
public:
    LightDrone(int life, int damage, float positionx = 800, float positiony = 200, int maxlife = 3);
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseLightDrone = 60.0f;

    int m_health = 1;
    int attack = 1;

    int vitesseLightDroneProjectile = 300;
    SDL_FRect LightDroneprojectile = projectile;
    
    void LightDroneMovement(Temps& temps, Affichage& affichage);
    void LightDroneprojectile(Temps& temps, Affichage& affichage);
};

