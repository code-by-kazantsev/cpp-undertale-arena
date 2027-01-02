#include "ExplosiveAttack.h"
#include <iostream> // Для cout и "\a"
#include <cstdlib>  // Для rand()

using namespace std;

// === ExplosiveAttack == //

void ExplosiveAttack::triggerExplosion(int ex, int ey) {
	int safeX = ex;
	int safeY = ey;

	if (safeX < 1) safeX = 1;
	if (safeX > shirina) safeX = shirina;
	if (safeY < 1) safeY = 1;
	if (safeY > dlina) safeY = dlina;

	int dirsX[8] = { 0, 0, -1, 1, -1, 1, -1, 1 };
	int dirsY[8] = { -1, 1, 0, 0, -1, -1, 1, 1 };

	for (int i = 0; i < 8; i++) 
		shrapnel[i] = { safeX, safeY, dirsX[i], dirsY[i], true }; 

	shrapnelTimer = 20;
	hasExploded = true;
	isActive = false;
	isResolved = true;
}

void ExplosiveAttack::updateShrapnelLogic(int px, int py) {
	for (int i = 0; i < 8; i++) {
		if (!shrapnel[i].isActive) continue;

		shrapnel[i].x += shrapnel[i].speedX;
		shrapnel[i].y += shrapnel[i].speedY;

		// Столкновение с игроком
		if (shrapnel[i].x == px && shrapnel[i].y == py && collisionTimer == 0) {
			hitX = px;
			hitY = py;
			playerHit = true;
			collisionTimer = 15;
			cout << "\a";
			shrapnel[i].isActive = false;
		}

		// Если вышел за границу — деактивируем
		if (shrapnel[i].x < 1 || shrapnel[i].x > shirina ||
			shrapnel[i].y < 1 || shrapnel[i].y > dlina) {
			shrapnel[i].isActive = false;
		}
	}

	if (shrapnelTimer > 0) shrapnelTimer--;
	else for (int i = 0; i < 8; i++) shrapnel[i].isActive = false;
}

void ExplosiveAttack::renderShrapnel(string& frame, int row, int col, bool& drawn) const {
	if (shrapnelTimer > 0 && !drawn) {
		for (int i = 0; i < 8; i++) {
			// Рисуем только если координаты в пределах поля
			if (shrapnel[i].isActive &&
				shrapnel[i].x >= 1 && shrapnel[i].x <= shirina &&
				shrapnel[i].y >= 1 && shrapnel[i].y <= dlina &&
				row == shrapnel[i].y && col == shrapnel[i].x) {
				frame += "<"; drawn = true;
			}
		}
	}
}

ExplosiveAttack::ExplosiveAttack() : shrapnelTimer(0), hasExploded(false) {
	for (int i = 0; i < 8; i++) shrapnel[i].isActive = false;
}

bool ExplosiveAttack::isAlive() const { return isActive || collisionTimer > 0 || shrapnelTimer > 0; }

void ExplosiveAttack::reset() { 
	Attack::reset(); 
	shrapnelTimer = 0; 
	hasExploded = false; 
	for (int i = 0; i < 8; i++) shrapnel[i].isActive = false; 
}
// ======================== //

// === MstitelnyyAttack === //

MstitelnyyAttack::MstitelnyyAttack(int startX, int startY) : projX(startX), projY(startY), speedX(0), speedY(0) {}

std::unique_ptr<Attack> MstitelnyyAttack::update(int px, int py) {
	if (collisionTimer > 0) collisionTimer--;
	else if (collisionTimer == 0 && (hitX != 0 || hitY != 0)) { hitX = 0; hitY = 0; }

	if (!hasExploded) {
		if (stateTimer == 0 || stateTimer % 5 == 0) {
			int dx = px - projX, dy = py - projY;
			int absDx = std::abs(dx), absDy = std::abs(dy);
			speedX = 0; speedY = 0;
			if (absDx > absDy) speedX = (dx > 0) ? 1 : -1;
			else if (absDy > absDx) speedY = (dy > 0) ? 1 : -1;
			else { speedX = (dx > 0) ? 1 : -1; speedY = (dy > 0) ? 1 : -1; }
			if (speedX == 0 && speedY == 0) { speedX = -1; speedY = -1; }
		}
		stateTimer++; projX += speedX; projY += speedY;
		int distX = std::abs(px - projX), distY = std::abs(py - projY);

		if (distX <= 1 && distY <= 1 && !isResolved) {
			hitX = px; hitY = py;
			playerHit = true;
			collisionTimer = 15;
			cout << "\a";
			hasExploded = true;
			isResolved = true; 
			isActive = false;
		}
		else if (stateTimer > 35 && !isResolved) triggerExplosion(projX, projY);
		
		else if ((projX < 1 || projX > shirina || projY < 1 || projY > dlina) && !isResolved)
			triggerExplosion(projX, projY);
	}
	updateShrapnelLogic(px, py);
	return nullptr;
}


void MstitelnyyAttack::render(string& frame, int row, int col, int px, int py, bool& drawn) const {
	if (collisionTimer > 0 && playerHit && row == hitY && col == hitX) { frame += "*"; drawn = true; }
	else if (collisionTimer > 0 && !playerHit && row == hitY && col == hitX) { frame += "O"; drawn = true; }
	else if (!hasExploded && row == projY && col == projX) { frame += "◄"; drawn = true; }
	renderShrapnel(frame, row, col, drawn);
}
// ======================== //

//  ProjectileAttack

ProjectileAttack::ProjectileAttack(): projX(0), projY(0), speedX(0), speedY(0) {}

std::unique_ptr<Attack> ProjectileAttack::update(int px, int py) {

	if (collisionTimer > 0) collisionTimer--;

	if (!isResolved) {
		if (stateTimer == 0) { projX = 2; projY = 2; speedX = 1; speedY = 1; }
		else {projX += speedX; projY += speedY;}
		stateTimer++;
	}

	int dx = std::abs(px - projX), dy = std::abs(py - projY);
	if (dx <= 1 && dy <= 1 && !isResolved) {
		hitX = px; hitY = py; 
		playerHit = true; 
		collisionTimer = 15; 
		cout << "\a";
		isResolved = true; 
		isActive = false;
	}
	else if ((projX < 1 || projX > shirina || projY < 1 || projY > dlina) && !isResolved) {
        projX -= speedX; projY -= speedY; hitX = projX; hitY = projY; 
		playerHit = false; 
		collisionTimer = 15;
        isResolved = true; 
		isActive = false;
        return make_unique<MstitelnyyAttack>(projX, projY);
    }
	return nullptr;
}

void ProjectileAttack::render(string& frame, int row, int col, int px, int py, bool& drawn) const {
	if (collisionTimer > 0 && playerHit && row == hitY && col == hitX) { frame += "*"; drawn = true; }
	else if (!isResolved && row == projY && col == projX) { frame += "►"; drawn = true; }
}
// ======================== //