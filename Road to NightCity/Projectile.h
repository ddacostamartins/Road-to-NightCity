#pragma once
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "Entity.h"
class Projectile : public Entity
{
	float x = 0.0f;
	float y = 0.0f;
	float Wide = 21.0f;
	float Height = 3.0f;
	SDL_FRect projectile{ x, y, Wide, Height };
};