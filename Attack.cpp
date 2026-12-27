#include "Attack.h"

Attack::Attack(): 
	isActive(false), stateTimer(0), hitX(0), hitY(0),
	collisionTimer(0), playerHit(false), isResolved(false) { }

Attack::~Attack() {}

bool Attack::isAlive() const {
	return isActive || collisionTimer > 0;
}

void Attack::reset() {
	isActive = false;
	stateTimer = 0;
	hitX = 0; hitY = 0;
	collisionTimer = 0;
	playerHit = false;
	isResolved = false;
}