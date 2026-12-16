#pragma once
#include <SDL3_image/SDL_image.h>
#include "Entity.h"
class Projectile : public Entity
{
	Projectile()
		: Entity("Projectile", 0, 0, 0, 21.0f, 3.0f, 0, 0) {
	}
};