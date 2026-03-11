#pragma once
#include "interfaces.h"
#include <cstdlib>
#include <ctime>

// ─── Input Generators ────────────────────────────────────────────────────────

// Modification 1 (original): fixed sequence generator
class SequentialInputGenerator : public IInputGenerator {
    int current = 1;
public:
    TurnInput generate() override {
        return TurnInput{ current++ };
    }
};

// Modification 1 (replacement): random input generator
class RandomInputGenerator : public IInputGenerator {
    int lo, hi;
public:
    explicit RandomInputGenerator(int lo = 1, int hi = 10)
        : lo(lo), hi(hi) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }
    TurnInput generate() override {
        return TurnInput{ lo + std::rand() % (hi - lo + 1) };
    }
};

// ─── Scoring Rules ───────────────────────────────────────────────────────────

class SimpleScoring : public IScoringRule {
public:
    int computeScore(const TurnInput& input) override {
        return input.value;   // base score == the drawn value
    }
};

// ─── Reward Rules ────────────────────────────────────────────────────────────

// Modification 2: reward differs from base score
//   odd  rounds → reward = baseScore + 2
//   even rounds → reward = baseScore * 2
class VariableRewardRule : public IRewardRule {
public:
    int computeReward(int baseScore, int round) override {
        if (round % 2 == 0) {
            return baseScore * 2;       // double on even rounds
        }
        else {
            return baseScore + 2;       // flat bonus on odd rounds
        }
    }
};
