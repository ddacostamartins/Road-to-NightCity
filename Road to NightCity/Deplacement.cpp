#include "Deplacement.h"

void Deplacement::deplacerDrone(const Event& event, const Temps& temps, Affichage& affichage) {
	if (event.dx != 0.0f || event.dy != 0.0f) {
		affichage.Drone.x -= event.dx * vitesseDrone * temps.deltaTemps;
		affichage.Drone.x = std::clamp(affichage.Drone.x, affichage.depart.x - margeDrone, affichage.depart.x + margeDrone);
		affichage.Drone.y += event.dy * vitesseDrone * temps.deltaTemps;
		affichage.Drone.y = std::clamp(affichage.Drone.y, 0.0f, static_cast<float>(affichage.hauteur) - affichage.Drone.h);
	}
}