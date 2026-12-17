#include "Entity.h"

Entity::Entity(std::string name, int life, int damage,int maxlife, float wide, float height, float positionx, float positiony)
	: Name(name),
   Life(life),
    Damage(damage),
    MaxLife(maxlife),
    Wide(wide),
    Height(height),
    PositionX(positionx),
    PositionY(positiony)
{
    if (MaxLife < 0)
        MaxLife = 0;

    if (MaxLife < 0)
        MaxLife = 0;

    if (Life > MaxLife)
        Life = MaxLife;

    if (PositionX < 0)
        PositionX = 0;

    if (PositionY < 0)
        PositionY = 0;
}

int Entity::GetLife() const
{
    return Life;
}

void Entity::SetLife(int value)
{
    if (value < 0)
        value = 0;

    if (value > MaxLife)
        value = MaxLife;

    Life = value;
}

int Entity::GetDamage() const
{
    return Damage;
}

void Entity::SetDamage(int value)
{
    if (value < 0)
        value = 0;

    Damage = value;
}
std::string Entity::GetName() const
{
    return Name;
}

void Entity::SetName(const std::string& value)
{
    Name = value;
}

float Entity::GetPositionX() const
{
    return PositionX;
}

float Entity::GetPositionY() const
{
    return PositionY;
}

void Entity::SetPositionX(int value)
{
    if (value < 0)
        value = 0;

    PositionX = static_cast<float>(value);
}

void Entity::SetPositionY(int value)
{
    if (value < 0)
        value = 0;

    PositionY = static_cast<float>(value);
}

float Entity::GetWide() const 
{
    return Wide;
}
float Entity::GetHeight() const {
    return Height;
}


void Entity::TakeDamage(int amount)
{
    Life -= amount;
    if (Life < 0)
        Life = 0;
}
