#pragma once
// #include <array>
#include <vector>
#include "european.hpp"

class FiniteDifferenceEngine {
    public:
        FiniteDifferenceEngine(std::size_t numTimeSteps, std::size_t numPriceSteps);
        double price(const EuropeanOption& option, const MarketData& mkt);
    private:
        std::size_t numTimeSteps_;
        std::size_t numPriceSteps_;
        double Smax_;

        std::vector<double> currentTimeStep_;
        std::vector<double> nextTimeStep_;
};