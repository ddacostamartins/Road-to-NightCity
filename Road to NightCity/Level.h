#pragma once
#include <string>
#include <vector>
#include "Enemy.h"

class Level
{
public:
    std::vector<Enemy*> enemies;
    int enemyCount = 0;

    bool loadLevel(int numero);
};