#include <iostream>
#include <cmath>
#include "european.hpp"
#include "montecarlo.hpp"

void test_analytical_parity() {
    EuropeanOption call(100, 1.0, true);
    EuropeanOption put(100, 1.0, false);
    MarketData mkt{90, 0.04, 0.2};

    double c = call.price(mkt);
    double p = put.price(mkt);
    double parity_target = mkt.S - 100 * std::exp(-mkt.r * 1.0);

    if (std::abs((c - p) - parity_target) < 1e-4) {
        std::cout << "[PASS] Put-Call Parity" << std::endl;
    } else {
        std::cout << "[FAIL] Put-Call Parity" << std::endl;
    }
}

void test_monte_carlo_convergence() {
    EuropeanOption call(100, 1.0, true);
    MarketData mkt{90, 0.04, 0.2};
    MonteCarloEngine engine;

    double analytical = call.price(mkt);
    double simulated = engine.simulatePrice(call, mkt, 1000000);

    if (std::abs(analytical - simulated) < 0.05) { // Within 5 cents
        std::cout << "[PASS] Monte Carlo Convergence" << std::endl;
    } else {
        std::cout << "[FAIL] MC Error: " << std::abs(analytical - simulated) << std::endl;
    }
}

int main() {
    test_analytical_parity();
    test_monte_carlo_convergence();
    return 0;
}