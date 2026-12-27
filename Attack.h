#pragma once

#include <memory>
#include <string>

const int dlina = 20, shirina = 20;

// === БАЗОВЫЙ КЛАСС === //
class Attack {
public:
	bool isActive;
	int stateTimer;
	int hitX, hitY;
	int collisionTimer;
	bool playerHit;
	bool isResolved;

	// Конструктор и деструктор
	Attack();
	virtual ~Attack();

	// Методы
	virtual std::unique_ptr<Attack> update(int px, int py) = 0;
	virtual void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const = 0;

	virtual bool isAlive() const;
	virtual void reset();
};