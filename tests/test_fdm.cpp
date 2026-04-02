#include "test_common.hpp"


class OptionTest : public ::testing::Test {
protected:
    MarketData mkt;
    void SetUp() override {
        mkt = {100.0, 0.03, 0.2}; // Standard starting point
    }
};

// Use TEST_F instead of TEST
TEST_F(OptionTest, FDMvsAnalytical) {
    EuropeanOption call(100.0, 1.0, true);
    FiniteDifferenceEngine fdm(20000, 100);
    EXPECT_NEAR(fdm.price(call, mkt), call.price(mkt), 0.02);
}