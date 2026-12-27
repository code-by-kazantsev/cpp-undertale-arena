#pragma once
#include "Attack.h" // Подключаем базу, чтобы наследоваться от неё


// === БАЗОВЫЙ КЛАСС ДЛЯ ВСЕХ ВОЛН === //
class BaseWaveAttack : public Attack {
protected:
	int currentWavePosition, safeGapIndex, movementDelayCounter;
	bool hasDamagedPlayerThisPass;
	char visualSymbol; int movementDirection, initialSpawnPosition, despawnBoundary;

	BaseWaveAttack(char symbol, int direction, int spawnPos, int despawnLimit);

	virtual bool isOnWaveLine(int row, int col) const = 0;
	virtual bool isInGap(int row, int col) const = 0;
	virtual void initializeSafeGap() = 0;

public:
	std::unique_ptr<Attack> update(int px, int py) override;

	void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const override;

	void reset() override;
};

// === ГОРИЗОНТАЛЬНАЯ ВОЛНА === //
class HorizontalWaveAttack : public BaseWaveAttack {
public:
	HorizontalWaveAttack();
	void initializeSafeGap() override;
	bool isOnWaveLine(int row, int col) const override;
	bool isInGap(int row, int col) const override;
};

// === ВЕРТИКАЛЬНАЯ ВОЛНА === //
class VerticalWaveAttack : public BaseWaveAttack {
public:
	VerticalWaveAttack();
	void initializeSafeGap() override;
	bool isOnWaveLine(int row, int col) const override;
	bool isInGap(int row, int col) const override;
};