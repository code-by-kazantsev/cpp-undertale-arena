#pragma once
#include "Attack.h" // Подключаем базу, чтобы наследоваться от неё

// === ПРОМЕЖУТОЧНЫЙ КЛАСС: ВСЁ, ЧТО ВЗРЫВАЕТСЯ === //
class ExplosiveAttack : public Attack {
protected:

	struct ShrapnelParticle { int x, y, speedX, speedY; bool isActive; };
	ShrapnelParticle shrapnel[8];
	int shrapnelTimer;
	bool hasExploded;

	void triggerExplosion(int ex, int ey);

	void updateShrapnelLogic(int px, int py);

	void renderShrapnel(std::string& frame, int row, int col, bool& drawn) const;

public:
	// Конструктор и деструктор
	ExplosiveAttack();

	// Методы
	bool isAlive() const override;
	void reset() override;
};



// === МСТИТЕЛЬНЫЙ СНАРЯД === //
class MstitelnyyAttack : public ExplosiveAttack {
private:
	int projX, projY, speedX, speedY;

public:
	MstitelnyyAttack(int startX, int startY);

	std::unique_ptr<Attack> update(int px, int py) override;

	void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const override;
};



// === ПУЛЯ === //
class ProjectileAttack : public Attack {
public:
	int projX, projY, speedX, speedY;
	ProjectileAttack();

	std::unique_ptr<Attack> update(int px, int py) override;

	void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const override;
};