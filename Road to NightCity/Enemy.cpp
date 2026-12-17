#include "Enemy.h"

Enemy::Enemy(int enemylife, int enemydamage, int enemymaxlife, float enemywide, float enemyheight, float enemypositionx, float enemypositiony)
	: Entity("Default name", enemylife, enemydamage, enemymaxlife, enemywide, enemyheight, enemypositionx, enemypositiony)
{

}

void Enemy::TakeDamage(int value)
{
	int attack = value;

	if (attack < 0)
		attack = 0;

	SetLife(GetLife() - attack);
}

int Enemy::Pointsondeath() {
	if (!Alive()){
		return 10;
	}
	return 0;
}