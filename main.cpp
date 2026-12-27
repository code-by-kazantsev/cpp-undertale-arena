#pragma execution_character_set("utf-8")

#include "Attack.h"
#include "WarningAttack.h"
#include "ExplosiveAttack.h"
#include "BaseWaveAttack.h"

#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <functional>
#include <cmath>

using namespace std;

// === МЕНЕДЖЕР ===
class AttackManager {
	vector<unique_ptr<Attack>> attacks;
public:
	void spawn(unique_ptr<Attack> attack) {
		attack->isActive = true;
		attacks.push_back(move(attack));
	}

	void updateAll(int px, int py) {
		for (auto& a : attacks) {
			if (a && a->isAlive()) {
				unique_ptr<Attack> spawned = a->update(px, py);
				if (spawned) { spawned->isActive = true; attacks.push_back(move(spawned)); }
			}
		}
		for (auto& a : attacks) { if (a && !a->isAlive()) { a->reset(); } }
	}

	void render(string& frame, int row, int col, int px, int py, bool& drawn) const {
		for (auto& a : attacks) {
			if (a && a->isAlive()) {
				a->render(frame, row, col, px, py, drawn);
				if (drawn) break;
			}
		}
	}

	int activeCount() const {
		int c = 0;
		for (auto& a : attacks) if (a && a->isActive) c++;
		return c;
	}
};

// === ФУНКЦИИ ===
void idiCursorVNachalo() {
	COORD coordinate{ 0, 0 };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinate);
}

void handleInput(int& px, int& py) {
	if ((GetAsyncKeyState('W') & 0x8000) && py > 1) py--;
	if ((GetAsyncKeyState('S') & 0x8000) && py < dlina) py++;
	if ((GetAsyncKeyState('A') & 0x8000) && px > 1) px--;
	if ((GetAsyncKeyState('D') & 0x8000) && px < shirina) px++;
}

void renderFrame(const AttackManager& manager, int px, int py, bool showExitHint) {
	string frame;
	for (int row = 0; row <= dlina + 1; row++) {
		for (int col = 0; col <= shirina + 1; col++) {
			bool drawn = false;
			if (row == 0 || row == dlina + 1 || col == 0 || col == shirina + 1) { frame += "█"; drawn = true; }
			if (!drawn) manager.render(frame, row, col, px, py, drawn);
			if (!drawn && row == py && col == px) { frame += "☻"; drawn = true; }
			if (!drawn) frame += " ";
		}
		frame += "\n";
	}
	frame += "========================\n";
	frame += "Активных атак: " + to_string(manager.activeCount()) + "\n";
	frame += "========================\n";
	if (showExitHint) frame += "[!] Нажмите ESC ещё раз для выхода\n";

	idiCursorVNachalo();
	cout << frame;
}

// === ГЛАВНЫЙ ЦИКЛ ===
int main() {
	SetConsoleOutputCP(CP_UTF8);
	srand(static_cast<unsigned int>(time(nullptr)));

	int px = dlina / 2, py = shirina / 2;
	bool running = true;
	AttackManager manager;

	auto lastEscTime = std::chrono::steady_clock::now();
	bool wasEscPressed = false, showExitHint = false, hasEscBeenPressedBefore = false;

	// === ПАТТЕРН ФАБРИКА ===
	using AttackFactory = std::function<unique_ptr<Attack>()>;
	const AttackFactory factories[] = {
		[]() { return make_unique<WarningAttack>(); },
		[]() { return make_unique<ProjectileAttack>(); },
		[]() { return make_unique<HorizontalWaveAttack>(); },
		[]() { return make_unique<VerticalWaveAttack>(); }
	};

	int pattern[] = { 0, 0, 1, 2, 3, 0, 0, 1, 2, 3 };
	int patternLen = size(pattern);
	int step = 0;

	// === ТАЙМЕР НА std::chrono ===
	// Инициализируем как "прошлое время", чтобы первая атака появилась мгновенно
	auto lastSpawnTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(1800);
	const auto spawnInterval = std::chrono::milliseconds(1800);

	while (running) {
		bool isEscPressed = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
		if (isEscPressed && !wasEscPressed) {
			auto now = std::chrono::steady_clock::now();
			if (hasEscBeenPressedBefore) {
				auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastEscTime).count();
				if (delta < 1500) running = false;
				else { lastEscTime = now; showExitHint = true; }
			}
			else {
				hasEscBeenPressedBefore = true; lastEscTime = now; showExitHint = true;
			}
		}
		wasEscPressed = isEscPressed;

		if (showExitHint) {
			auto now = std::chrono::steady_clock::now();
			if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastEscTime).count() > 2000) {
				showExitHint = false;
			}
		}

		handleInput(px, py);

		// === СПАВН ПО РЕАЛЬНОМУ ВРЕМЕНИ ===
		auto now = std::chrono::steady_clock::now();
		if (now - lastSpawnTime >= spawnInterval) {
			manager.spawn(factories[pattern[step]]());
			step = (step + 1) % patternLen;
			lastSpawnTime = now;
		}

		manager.updateAll(px, py);
		renderFrame(manager, px, py, showExitHint);
		Sleep(30);
	}
	return 0;
}