#include <iostream>
#include <cmath>
#include <iomanip>
#include "european.hpp"
#include "montecarlo.hpp"
#include "fdm.hpp"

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

void test_fdm_convergence() {
    EuropeanOption call(100, 1.0, true);
    MarketData mkt{90, 0.04, 0.2};

    FiniteDifferenceEngine fdmEngine(std::size_t(2000), std::size_t(100));   // 100 price steps, 20000 time stamps

    double analytical = call.price(mkt);
    double fdmPrice = fdmEngine.price(call, mkt);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Analytical: " << analytical << " | FDM: " << fdmPrice << std::endl;

    if (std::abs(analytical - fdmPrice) < 0.02) { // Within 2 cents
        std::cout << "[PASS] FDM Convergence" << std::endl;
    } else {
        std::cout << "[FAIL] FDM Error: " << std::abs(analytical - fdmPrice) << std::endl;
    }



}

int main() {
std::cout << "--- Starting Quant Suite Tests ---" << std::endl;
    test_analytical_parity();
    test_monte_carlo_convergence();
    test_fdm_convergence();
    return 0;
}