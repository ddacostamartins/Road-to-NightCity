#include "temps.h"

void Temps::update() {
	precedent = maintenant;
	maintenant = SDL_GetTicksNS();

	// Calcul du delta temps en secondes (1.0e9 nanosecondes = 1 seconde)
	// On s'assure de caster correctement et de limiter à 0.1 max (pour éviter les saccades si la fenêtre freeze)
	deltaTemps = static_cast<float>(
		std::min(static_cast<double>(maintenant - precedent) / 1.0e9, 0.1)
		);
}