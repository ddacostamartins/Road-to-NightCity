#pragma once
#include "temps.h"
#include <SDL3/SDL_rect.h>
class Entity
{
protected:
    int m_health = 1;
    int attack = 1;
    float Wide = 0;
    float Height = 0;
    float x = 0;
    float y = 0;

	float projectileWide = 21.0f;
	float projectileHeight = 3.0f;
	float projectileX = 0;
	float projectileY = 0;
public:
    int  GetHealth() const { return m_health; }
    int  GetAttack() const { return attack; }
    void SetHealth(int h) { m_health = h; }
    bool Alive() const { return m_health > 0; }
    virtual void TakeDamage(int amount);

    const SDL_FRect projectile{ projectileX, projectileY, projectileWide, projectileHeight };
};

//Fonctions a rajouter : Shoot, Movement, 