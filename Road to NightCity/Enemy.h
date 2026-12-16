#pragma once
#include "Entity.h"
class Enemy :
    public Entity
{

    int i = 0;
    virtual int Pointsondeath();
    int EnnemiesNumber = i;
};

