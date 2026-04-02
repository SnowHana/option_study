#include "test_common.hpp"


TEST(MonteCarloTest, PriceConvergence) {
    EuropeanOption call(100.0, 1.0, true);
    MarketData mkt{95.0, 0.05, 0.25};
    MonteCarloEngine mce;
    double mcPrice = mce.simulatePrice(call, mkt, 100000);

    double analytical = call.price(mkt);
    EXPECT_RELATIVE_NEAR(mcPrice, analytical, 0.01);
}