#pragma once
#include <SDL3_image/SDL_image.h>
#include "Entity.h"
class Projectile : public Entity
{
	

	float projectileWide = 21.0f;
	float projectileHeight = 3.0f;
	float projectileX = 0;
	float projectileY = 0;

	SDL_FRect projectile{ projectileX, projectileY, projectileWide, projectileHeight };
};