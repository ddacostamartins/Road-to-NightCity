#pragma once
#include "temps.h"
#include <SDL3/SDL_rect.h>
#include <string>
class Entity
{
protected:
    std::string Name;
    int Life;
    int Damage;
    int MaxLife;
    float Wide;
    float Height;
    float PositionX;
    float PositionY;

	float projectileWide = 21.0f;
	float projectileHeight = 3.0f;
	float projectileX = 0;
	float projectileY = 0;
public:
    int GetLife() const;
    void SetLife(int value);

    int GetDamage() const;
    void SetDamage(int value);

    std::string GetName() const;
    void SetName(const std::string& value);

    int GetPositionX() const;
    int GetPositionY() const;

    void SetPositionX(int value);
    void SetPositionY(int value);

	Entity(std::string name, int life, int damage,int maxlife, float wide, float height, float positionx, float positiony) {}
    virtual ~Entity() = default;
  
    bool Alive() const { return Life > 0; }
    virtual void TakeDamage(int amount);

    const SDL_FRect projectile{ projectileX, projectileY, projectileWide, projectileHeight };
};

//Fonctions a rajouter : Shoot, Movement, 