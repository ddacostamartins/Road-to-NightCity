#pragma once

#include "Affichage.h"
#include "Event.h"
#include "temps.h"

class Deplacement 
{
public:
    void deplacerDrone(const Event& event, const Temps& temps, Affichage& affichage);
private:
    float vitesseDrone = 120.0f;
    float margeDrone = 100.0f;
};