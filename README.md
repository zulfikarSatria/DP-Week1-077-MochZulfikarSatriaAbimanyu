## Reflection

### 1. What is the invariant structure in your program?

The invariant is the **6-phase order** defined inside `RunSession::run()`:

1. Generate input  
2. Compute base score  
3. Compute reward  
4. Update money  
5. Shop phase  
6. Advance round  

This sequence is the structural backbone of the game. It must never be reordered or broken, because the phases depend on each other in a strict data-flow chain: the score depends on the input, the reward depends on the score, and money can only be updated after the reward is known. `RunSession` is the guardian of this order — it is the one thing that should never change between modifications.

### 2. Which parts are mutable?

Everything **outside** `RunSession` is mutable:

- **`IInputGenerator`** — how values are drawn each round (sequential, random, card-based, etc.)
- **`IScoringRule`** — how a raw input value becomes a base score (multipliers, hand types, joker bonuses, etc.)
- **`IRewardRule`** — how the base score translates into money (flat, scaled, round-dependent, etc.)
- **`ShopSystem`** — what offers appear and what purchasing does

These components can be swapped, extended, or replaced without the loop caring at all.

### 3. When you replaced the InputGenerator, why didn't RunSession change?

`RunSession` only knows about the `IInputGenerator` interface — it calls `generate()` and receives a `TurnInput`. It has no idea whether the implementation is sequential, random, or reads from a file. When I replaced `SequentialInputGenerator` with `RandomInputGenerator`, I only changed **one line in `main.cpp`** (the construction site). `RunSession` was untouched because its contract with the generator is purely through the abstract interface. The invariant (call `generate()` in phase 1) remained identical; only the *behavior behind that call* changed.

### 4. What would happen if scoring logic was placed inside RunSession?

Two problems would emerge immediately:

1. **The invariant becomes coupled to mutable behavior.** Any time scoring rules need to change — say, adding a multiplier joker — you would have to edit `RunSession` itself. A class that should never change now changes constantly.

2. **The system becomes impossible to test and extend in isolation.** You cannot swap scoring strategies, unit-test them independently, or have different run types (normal vs. boss round) with different rules. Everything collapses into one bloated class that violates the Single Responsibility Principle.

In short: `RunSession` would cease to be a stable structural guardian and would become a mutable blob — breaking the very discipline this architecture is designed to enforce.
