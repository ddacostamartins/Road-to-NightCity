#pragma once
#include "Enemy.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include <vector>
class HeavyDrone :
    public Enemy
{
public :
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseLightDrone = 6.0f;

    HeavyDrone(int heavydronelife, int heavydronedamage = 2, int heavydronemaxlife = 5, float heavydronewide = 150.0f, float heavydroneheight = 150.0f, float heavydronepositionx = 800.0f, float heavydronepositiony = 200.0f);
    int Timetoshoot(int startingcount);
    void HeavyDroneprojectile(Temps& temps, Affichage& affichage);
    std::vector<Projectile*> heavydroneprojectiles;
    
};


