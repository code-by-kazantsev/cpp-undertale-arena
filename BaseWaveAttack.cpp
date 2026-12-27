#include "BaseWaveAttack.h"
#include <iostream> // Для cout и "\a"
#include <cstdlib>  // Для rand()

using namespace std;

// BaseWaveAttack
BaseWaveAttack::BaseWaveAttack(char symbol, int direction, int spawnPos, int despawnLimit):
	visualSymbol(symbol), movementDirection(direction), initialSpawnPosition(spawnPos),
	despawnBoundary(despawnLimit), currentWavePosition(0), safeGapIndex(0),
	movementDelayCounter(0), hasDamagedPlayerThisPass(false) {
}

unique_ptr<Attack> BaseWaveAttack::update(int px, int py) {
	if (collisionTimer > 0) collisionTimer--;
	if (stateTimer == 0) { currentWavePosition = initialSpawnPosition; movementDelayCounter = 0; initializeSafeGap(); }
	if (stateTimer < 15) { stateTimer++; return nullptr; }

	stateTimer++; movementDelayCounter++;
	if (movementDelayCounter >= 3) { currentWavePosition += movementDirection; movementDelayCounter = 0; }

	bool isPlayerInWave = isOnWaveLine(py, px) && !isInGap(py, px);
	if (isPlayerInWave && !hasDamagedPlayerThisPass && !isResolved) {
		hitX = px; hitY = py; playerHit = true; collisionTimer = 15; cout << "\a";
		hasDamagedPlayerThisPass = true; isResolved = true;
	}
	if (!isPlayerInWave) { hasDamagedPlayerThisPass = false; isResolved = false; }
	if ((movementDirection < 0 && currentWavePosition < despawnBoundary) ||
		(movementDirection > 0 && currentWavePosition > despawnBoundary)) {
			isActive = false;
	}
		return nullptr;
}

void BaseWaveAttack::render(string& frame, int row, int col, int px, int py, bool& drawn) const {
		if (isOnWaveLine(row, col) && !isInGap(row, col)) { frame += visualSymbol; drawn = true; }
}

void BaseWaveAttack::reset() { Attack::reset(); hasDamagedPlayerThisPass = false; }
// ======================== //

// HorizontalWaveAttack
HorizontalWaveAttack::HorizontalWaveAttack() : BaseWaveAttack('=', -1, shirina, 1) {}
void HorizontalWaveAttack::initializeSafeGap() { safeGapIndex = 1 + rand() % (shirina - 1); }
bool HorizontalWaveAttack::isOnWaveLine(int row, int col) const { return (row == currentWavePosition); }
bool HorizontalWaveAttack::isInGap(int row, int col) const {
	return (col == safeGapIndex || col == safeGapIndex + 1);
}
// ======================== //

// VerticalWaveAttack
VerticalWaveAttack::VerticalWaveAttack() : BaseWaveAttack('I', 1, 1, shirina + 1) {}
void VerticalWaveAttack::initializeSafeGap() { safeGapIndex = 1 + rand() % (dlina - 1); }
bool VerticalWaveAttack::isOnWaveLine(int row, int col) const { return (col == currentWavePosition); }
bool VerticalWaveAttack::isInGap(int row, int col) const {
		return (row == safeGapIndex || row == safeGapIndex + 1);
}
// ======================== //