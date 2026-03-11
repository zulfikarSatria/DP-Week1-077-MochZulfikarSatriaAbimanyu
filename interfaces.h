#pragma once
#include <string>

// ─── Data ───────────────────────────────────────────────────────────────────

struct TurnInput {
    int value;
};

// ─── Interfaces ─────────────────────────────────────────────────────────────

class IInputGenerator {
public:
    virtual ~IInputGenerator() = default;
    virtual TurnInput generate() = 0;
};

class IScoringRule {
public:
    virtual ~IScoringRule() = default;
    virtual int computeScore(const TurnInput& input) = 0;
};

class IRewardRule {
public:
    virtual ~IRewardRule() = default;
    virtual int computeReward(int baseScore, int round) = 0;
};
