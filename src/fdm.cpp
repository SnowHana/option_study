#include "fdm.hpp"
#include <vector>

FiniteDifferenceEngine::FiniteDifferenceEngine(std::size_t numTimeSteps, std::size_t numPriceSteps) 
:   numTimeSteps_(numTimeSteps),
    numPriceSteps_(numPriceSteps),
    Smax_(0.0) {
    // Init grid
    currentTimeStep_.resize(numPriceSteps + 1, 0.0);
    nextTimeStep_.resize(numPriceSteps + 1, 0.0);
}

double FiniteDifferenceEngine::price(const EuropeanOption& option, const MarketData& mkt) {
    /**
     * @brief Black-Scholes Heat Equation solver
     * Build a 2D mesh : Stock Price (S) x Time (t)
     * Base Case : When option expires, Payoff is explicitly known
     * Recursive Case : Top-Down approach, use "tomorrow" info to fill in "today" info (From Expiry to Today)
     * Weight (a, b, c) : From Black-Scholes PDE (Drift, Diffusion)
     * https://www.quantstart.com/articles/C-Explicit-Euler-Finite-Difference-Method-for-Black-Scholes/
     * John C. Hull, Options, Futures, and Other Derivatives. Look for the section on "Finite Difference Methods."
     * 
     */
    // 1. Param Set up
    double Smax = mkt.S * 3;
    double deltaS = Smax / numPriceSteps_;
    double deltaT = option.getExpiry() / numTimeSteps_;

    // 2. Base case (Boundary at Expiry)
    for (auto i = 0; i < currentTimeStep_.size(); ++i) {
        currentTimeStep_[i] = option.payOff(i * deltaS);
    }

    // 3. Backward Loop
    std::vector<double> coeffs;
    for (auto j = numTimeSteps_ - 1; j >= 0; j--) {
        for (auto i = 1; i < numPriceSteps_; ++i) {
            // V_ij = a_i V_(i-1, j+1) + b_i V_(i, j+1) + c_i V_(i+1, j+1)
            double a = 0.5 * deltaT * ((mkt.vol * mkt.vol * i * i) - mkt.r * i);
            double b = 1.0 - deltaT * ((mkt.vol * mkt.vol * i * i) + mkt.r);
            double c = 0.5 * deltaT * ((mkt.vol * mkt.vol * i * i) + mkt.r * i);

            currentTimeStep_[i] = a * nextTimeStep_[i - 1] + b * nextTimeStep_[i] 
                                    + c * nextTimeStep_[i + 1];
        }
        // 4. Boundary Condition (S = 0, S_max is not filled)
        if (option.getIsCall()) {
            currentTimeStep_[0] = 0.0;
            currentTimeStep_[numTimeSteps_ - 1] = Smax - option.getStrike() * std::exp(-mkt.r * (option.getExpiry() - j) * deltaT);
        } else {
            currentTimeStep_[0] = option.getStrike() * std::exp(-mkt.r * (option.getExpiry() - j) * deltaT);
            currentTimeStep_[numTimeSteps_ - 1] = 0.0;
        }

        // 5. Update nexttime
        std::swap(nextTimeStep_, currentTimeStep_);
    }

    // 6. Linear interpolation : Fractional index, assume its striaght line btw index
    double S_idx = mkt.S / deltaS;
    std::size_t i = static_cast<std::size_t>(std::floor(S_idx));
    double fraction = S_idx - i;
    return nextTimeStep_[i] * (1.0 - fraction) + nextTimeStep_[i + 1] * fraction;


}