#include <cmath>
#include <random>
#include "montecarlo.hpp"

double MonteCarloEngine::simulatePrice(const EuropeanOption& option, const MarketData& mkt, int numSimulation) const {
    /**
     * @brief Simulate avg price of option at expiry
     * @pre Assume mkt.vol is a market volatality
     * @return 
     */
    std::mt19937 rng(std::random_device{}());
    std::normal_distribution<double> norm(0.0, 1.0);
    
    double expiry = option.getExpiry();
    // TODO : Should we use impliedVolatality? incorporate that to mkt?

    // 1. SDE Constant
    double drift = (mkt.r - (mkt.vol * mkt.vol) / 2) * expiry;
    double volScale = mkt.vol * std::sqrt(expiry);

    // 2. Accum.
    double netPayoff = 0;

    for (size_t i = 0; i < numSimulation; ++i) {
        double Z = norm(rng);
        double S_Terminal = mkt.S * std::exp(drift + volScale * Z);
        netPayoff += option.payOff(S_Terminal);
    }

    double avgNetPayoff = netPayoff / numSimulation;
    return std::exp(-mkt.r * expiry) * avgNetPayoff;

}