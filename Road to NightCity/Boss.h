#pragma once
#include "Enemy.h"
class Boss :
    public Enemy
{
    int m_health = 20;
    int attack = 2;
};
// Fonctions a rajouter : Phase(1&2) puis override Health, Fire, et dmg