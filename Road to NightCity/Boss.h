#pragma once
#include "Enemy.h"
class Boss :
    public Enemy
{
public :
    Boss(int Bosslife, int Bossdamage = 3, int Bossmaxlife = 10, float Bosswide = 200.0f, float Bossheihgt = 200.0f, float Bosspositionx = 800.0f, float Bosspositiony = 200.0f);
    int m_health = 20;
    int attack = 2;
};
// Fonctions a rajouter : Phase(1&2) puis override Health, Fire, et dmg