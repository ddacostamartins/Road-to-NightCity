#include "Enemy.h"

Enemy::Enemy(int enemylife, int enemydamage, int enemymaxlife, float enemywide, float enemyheight, float enemypositionx, float enemypositiony)
	: Entity("Default name", enemylife, enemydamage, enemymaxlife, enemywide, enemyheight, enemypositionx, enemypositiony)
{

}

int Enemy::Pointsondeath() {
	if (!Alive()){
		return 0;
	}
}