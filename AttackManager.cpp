#include "AttackManager.h"

void AttackManager::spawn(std::unique_ptr<Attack> attack) {
		attack->isActive = true;
		attacks.push_back(move(attack));
	}

void AttackManager::updateAll(int px, int py) {
	for (auto& a : attacks) {
		if (a && a->isAlive()) {
		    std::unique_ptr<Attack> spawned = a->update(px, py);
			if (spawned) { spawned->isActive = true; attacks.push_back(move(spawned)); }
		}
	}
	for (auto& a : attacks) { if (a && !a->isAlive()) { a->reset(); } }
}

void AttackManager::render(std::string& frame, int row, int col, int px, int py, bool& drawn) const {
	for (auto& a : attacks) {
		if (a && a->isAlive()) {
            a->render(frame, row, col, px, py, drawn);
			if (drawn) break;
		}
    }
}

int AttackManager::activeCount() const {
	int active_count = 0;
	for (auto& a : attacks) if (a && a->isActive) active_count++;
	return active_count;
}