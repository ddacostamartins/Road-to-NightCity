#pragma once
#include "Entity.h"
#include "Level.h"

class Enemy : public Entity
{
protected:

public:

    Enemy()
        : Entity("Enemy", 0, 0, 0, 0, 0, 0, 0)
    {
    }

    Enemy(int enemylife, int enemydamage,int enemymaxlife, float enemywide, float enemyheight, float enemypositionX, float enemypositionY);

    void TakeDamage(int value);

    bool canMoveTo(const Level& level, int x, int y,
        int ignoredEnemy = -1,
        bool isHero = false);
    void enemymovement(Level& level);
    int Pointsondeath();
};