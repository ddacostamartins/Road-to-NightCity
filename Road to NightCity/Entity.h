#pragma once
class Entity
{
protected:
    int m_health = 1;
    int attack = 1;

    int  GetHealth() const { return m_health; }
    int  GetAttack() const { return attack; }
    void SetHealth(int h) { m_health = h; }
    bool Alive() const { return m_health > 0; }
    virtual void TakeDamage(int amount);

    void Shoot();
};

//Fonctions a rajouter : Shoot, Movement, 