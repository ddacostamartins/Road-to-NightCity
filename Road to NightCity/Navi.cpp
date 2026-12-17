#include "Navi.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <iostream>

void Navi::NaviMovement(Temps& temps, Affichage& affichage) {
	if (dx != 0.0f) {
		affichage.Navi.x -= 100 * vitesseNavi * temps.deltaTemps;
		affichage.Navi.x = std::clamp(affichage.Navi.x, 0.0f, static_cast<float>(affichage.largeur) - affichage.Navi.w);
	}
}

void Navi::Naviprojectile(Temps& temps, Affichage& affichage) {

}