//AttackManager.h
#pragma once
#include "Attack.h"
#include <vector>
#include <memory>

class AttackManager {
    private:
    	std::vector<std::unique_ptr<Attack>> attacks;
    public:
        void spawn(std::unique_ptr<Attack> attack);
        void updateAll(int px, int py);
        void render(std::string& frame, int row, int col, int px, int py, bool& drawn) const;
        int activeCount() const;
};