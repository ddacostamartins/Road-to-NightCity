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
public:
    int GetLife() const;
    void SetLife(int value);

    int GetDamage() const;
    void SetDamage(int value);

    std::string GetName() const;
    void SetName(const std::string& value);

    float GetPositionX() const;
    float GetPositionY() const;

    void SetPositionX(int value);
    void SetPositionY(int value);

    float GetWide() const;
    float GetHeight() const;

    Entity(std::string name, int life, int damage, int maxlife, float wide, float height, float positionx, float positiony);
    virtual ~Entity() = default;

    bool Alive() const { return Life > 0; }
    virtual void TakeDamage(int amount);
};

//Fonctions a rajouter : Shoot, Movement, 