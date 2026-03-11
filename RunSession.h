#pragma once
#include "interfaces.h"
#include "ShopSystem.h"
#include <iostream>
#include <memory>

// ─── RunSession ──────────────────────────────────────────────────────────────
// Owns the INVARIANT: the fixed 6-phase order.
// It knows NOTHING about how input is generated, how scoring works,
// or how rewards are calculated — those concerns live in injected strategies.

class RunSession {
    IInputGenerator* inputGen;
    IScoringRule* scoring;
    IRewardRule* reward;
    ShopSystem       shop;

    int money = 0;
    int rounds = 3;

public:
    RunSession(IInputGenerator* gen,
        IScoringRule* sc,
        IRewardRule* rw)
        : inputGen(gen), scoring(sc), reward(rw) {
    }

    void run() {
        std::cout << "=== RUN START ===\n\n";

        for (int r = 1; r <= rounds; ++r) {
            std::cout << "Round " << r << "\n";

            // Phase 1 — Generate input
            TurnInput input = inputGen->generate();
            std::cout << "[PLAY]   input generated: " << input.value << "\n";

            // Phase 2 — Compute base score
            int base = scoring->computeScore(input);
            std::cout << "[SCORE]  base score: " << base << "\n";

            // Phase 3 — Compute reward
            int gain = reward->computeReward(base, r);

            // Phase 4 — Update money
            money += gain;
            std::cout << "[REWARD] gain: " << gain
                << " | money: " << money << "\n";

            // Phase 5 — Shop phase
            shop.runShop(money);

            // Phase 6 — Advance round
            std::cout << "\n";
        }

        std::cout << "=== RUN END ===\n";
        std::cout << "Final money: " << money << "\n";
    }
};
