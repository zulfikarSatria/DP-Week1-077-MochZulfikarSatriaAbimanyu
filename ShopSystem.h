#pragma once
#include <iostream>
#include <string>

struct ShopOffer {
    std::string name;
    int bonus;
    int cost;
};

class ShopSystem {
    // Hardcoded offers for the demo shop
    ShopOffer offers[3] = {
        { "Bonus",   2, 2 },
        { "Booster", 5, 4 },
        { "Jackpot", 10, 8 },
    };
    int index = 0;

public:
    // Present an offer; auto-skip (player has no choice UI here)
    void runShop(int& money) {
        const ShopOffer& offer = offers[index % 3];
        ++index;

        std::cout << "[SHOP] offered: " << offer.name
            << "(+" << offer.bonus << ") cost " << offer.cost << "\n";

        if (money >= offer.cost) {
            money -= offer.cost;
            // Reward bonus is conceptual — real Balatro would apply to scoring
            std::cout << "[SHOP] purchased! money left: " << money << "\n";
        }
        else {
            std::cout << "[SHOP] skipped (not enough money)\n";
        }
    }
};
