#pragma once
#include "Enemy.h"
class HeavyDrone :
    public Enemy
{
public :
    HeavyDrone(int heavydronelife, int heavydronedamage = 2, int heavydronemaxlife = 5, float heavydronewide = 150.0f, float heavydroneheihgt = 150.0f, float heavydronepositionx = 800.0f, float heavydronepositiony = 200.0f);
    int m_health = 2;
    int attack = 1;
};

