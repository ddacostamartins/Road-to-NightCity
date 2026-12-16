#pragma once

#include <string>

#include "Enemy.h"
#include <vector>

class Level
{
public:
    std::vector<Enemy*> enemies;
    int enemyCount = 0;
    
    bool loadLevel(int numero);
};

