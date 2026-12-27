#include "WarningAttack.h"
#include <iostream> // Для cout и "\a"
#include <cstdlib>  // Для rand()

using namespace std;

// Конструктор
WarningAttack::WarningAttack() : initialized(false) {
	for (int i = 0; i < 5; i++) {
		warnX[i] = 0;
		warnY[i] = 0;
		hitResult[i] = false;
	}
}

// Метод update
unique_ptr<Attack> WarningAttack::update(int px, int py) {
	if (collisionTimer > 0) collisionTimer--;

	if (!initialized) {
		for (int i = 0; i < 5; i++) {
			warnX[i] = 1 + rand() % dlina;
			warnY[i] = 1 + rand() % shirina;
		}
		initialized = true;
	}

	stateTimer++;
	if (stateTimer >= 30 && !isResolved) {
		bool anyHit = false;

		for (int i = 0; i < 5; i++) {
			if (px == warnX[i] && py == warnY[i]) {
				hitResult[i] = true;
				anyHit = true;
			}
			else hitResult[i] = false;
		}

		if (anyHit) { cout << "\a"; }

		collisionTimer = 15;
		isResolved = true;
		isActive = false;
	}
	return nullptr;
}

// Метод render
void WarningAttack::render(string& frame, int row, int col, int px, int py, bool& drawn) const {
	if (!drawn && initialized) {
		for (int i = 0; i < 5; i++) {
			if (row == warnY[i] && col == warnX[i]) {
				if (collisionTimer > 0) { frame += hitResult[i] ? "*" : "O"; }
				else { frame += "!"; }
				drawn = true;
				break;
			}
		}
	}
}

// Метод reset
void WarningAttack::reset() {
	Attack::reset(); // Сначала вызываем сброс базового класса
	initialized = false;
	for (int i = 0; i < 5; i++) {
		warnX[i] = 0;
		warnY[i] = 0;
		hitResult[i] = false;
	}
}