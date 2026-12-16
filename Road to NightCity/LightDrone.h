#pragma once
#include "Enemy.h"
class LightDrone :
    public Enemy
{
public:
    float dx = 0.0f;
    float dy = 0.0f;
    float vitesseDrone = 120.0f;

    int m_health = 1;
    int attack = 1;

    int vitesseLightDroneProjectile = 300;
    SDL_FRect LightDroneprojectile = projectile;
    
    void LightDroneMovement(Temps& temps, Affichage& affichage);
    void LightDroneprojectile(Temps& temps, Affichage& affichage);
};

