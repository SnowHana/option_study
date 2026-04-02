#include <gtest/gtest.h>
#include "european.hpp"
#include "fdm.hpp"
#include "montecarlo.hpp"

// FDM Test
TEST(FDMTest, CallOptionConvergence) {
    EuropeanOption call(100.0, 1.0, true);
    MarketData mkt{90.0, 0.04, 0.2};
    FiniteDifferenceEngine fdm(20000, 100);

    double analytical = call.price(mkt);
    double fdmPrice = fdm.price(call, mkt);

    EXPECT_NEAR(fdmPrice, analytical, 0.02);
}

// Put-Call Parity
TEST(OptionMath, PutCallParity) {
    EuropeanOption call(100.0, 1.0, true);
    EuropeanOption put(100.0, 1.0, false);
    MarketData mkt{95.0, 0.05, 0.25};

    double c = call.price(mkt);
    double p = put.price(mkt);
    double strikePV = 100.0 * std::exp(-0.05 * 1.0);

    EXPECT_NEAR(c - p, mkt.S - strikePV, 1e-4);
}

TEST(MonteCarloTest, PriceConvergence) {
    EuropeanOption call(100.0, 1.0, true);
    MarketData mkt{95.0, 0.05, 0.25};
    MonteCarloEngine mce;
    double mcPrice = mce.simulatePrice(call, mkt, 100000);

    double analytical = call.price(mkt);
// TODO: Relative error approach
(mcPrice, analytical, 0.5);
}