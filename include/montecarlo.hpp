#pragma once
#include "european.hpp"

class MonteCarloEngine {
    public:
        double simulatePrice(const EuropeanOption& option, const MarketData& mkt, int numSimulation = 10000) const;
};