#pragma once
#include "Attack.h" // Подключаем базу, чтобы наследоваться от неё
#include <string>   // Для std::string
#include <memory>   // Для std::unique_ptr

// === ПРЕДУПРЕЖДЕНИЕ === //
class WarningAttack : public Attack {
public:
	int warnX[5], warnY[5];
	bool hitResult[5];
	bool initialized;

	// Конструктор и деструктор
	WarningAttack();

	// Методы
	std::unique_ptr<Attack> update(int px, int py) override;
	void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const override;
	void reset() override;
};