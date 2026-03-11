#include "RunSession.h"
#include "implementations.h"

int main() {
    // ── Compose the run with chosen strategies ──────────────────────────────
    // Modification 1: swap SequentialInputGenerator → RandomInputGenerator
    // without touching RunSession at all.
    RandomInputGenerator gen;      // <-- change this line to swap generators
    SimpleScoring        scoring;
    VariableRewardRule   reward;   // Modification 2: reward ≠ base score

    RunSession session(&gen, &scoring, &reward);
    session.run();

    return 0;
}
