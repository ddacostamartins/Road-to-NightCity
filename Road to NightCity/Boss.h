#pragma once
#include "Enemy.h"
#include "temps.h"
#include "Event.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include <vector>
class Boss :
    public Enemy
{
public :
    Boss(int Bosslife = 20, int Bossdamage = 3, int Bossmaxlife = 20, float Bosswide = 200.0f, float Bossheight = 200.0f, float Bosspositionx = 800.0f, float Bosspositiony = 200.0f);
    std::vector<Projectile*> bossprojectiles;
    float dx = -100.0f;
    float dy = 0.0f;
    float vitesseLightDrone = 60.0f;
    void Bossprojectile(Temps& temps, Affichage& affichage);
    void Phase2();
    int Timetoshoot(int startingcount);
};

// Fonctions a rajouter : Phase(1&2) puis override Health, Fire, et dmg