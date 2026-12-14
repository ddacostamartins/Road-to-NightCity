#include "Entity.h"
void Entity::TakeDamage(int amount)
{
    m_health -= amount;
    if (m_health < 0)
        m_health = 0;
}
void Entity::Shoot() {
	SDL_FRect projectile{ projectileX, projectileY, projectileWide, projectileHeight };
    
}