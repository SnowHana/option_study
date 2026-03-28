#include <cmath>
#include <iostream>
#include <algorithm>
#include "european.hpp"


double normalCDF(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2));
}

double normalPDF(double x) {
    return std::exp(-x * x / 2) / std::sqrt(2 * M_PI);
}

double EuropeanOption::d1(const MarketData& mkt) const {
    return (std::log(mkt.S / strike_) + (mkt.r + mkt.vol * mkt.vol / 2) * expiry_) / (mkt.vol * std::sqrt(expiry_));
}

double EuropeanOption::d2(const MarketData& mkt) const {
    return d1(mkt) - mkt.vol * std::sqrt(expiry_); 
}

double EuropeanOption::price(const MarketData& mkt) const {
    /**
     * @brief Black-Scholes pricing model
     * https://www.investopedia.com/terms/b/blackscholes.asp
     * 
     */

    double current_d1 = d1(mkt);
    double current_d2 = d2(mkt);
    if (isCall_) {
        return mkt.S * normalCDF(current_d1) - normalCDF(current_d2) * strike_ * std::exp(-mkt.r * expiry_);
    } else {
        return normalCDF(-current_d2) * strike_ * std::exp(-mkt.r * expiry_) - mkt.S * normalCDF(-current_d1);
    }
};

double EuropeanOption::payOff(double S_Terminal) const {
    if (isCall_) {
        return std::max(S_Terminal - strike_ , 0.0);
    } else {
        return std::max(strike_ - S_Terminal , 0.0);
    }
}

double EuropeanOption::delta(const MarketData& mkt) const {
    if (isCall_) {
        return normalCDF(d1(mkt));
    } else {
        return normalCDF(d1(mkt)) - 1;
    }
}

double EuropeanOption::gamma(const MarketData& mkt) const {
    return normalPDF(d1(mkt)) / (mkt.S * mkt.vol * std::sqrt(expiry_));
}

double EuropeanOption::vega(const MarketData& mkt) const {
    return mkt.S * normalPDF(d1(mkt)) * std::sqrt(expiry_);
}

double EuropeanOption::theta(const MarketData& mkt) const {
    if (isCall_) {
        return -mkt.S * normalPDF(d1(mkt)) * mkt.vol / (2 * std::sqrt(expiry_)) 
            - mkt.r * strike_ * std::exp(-mkt.r * expiry_) * normalCDF(d2(mkt));
    } else {
        return -mkt.S * normalPDF(d1(mkt)) * mkt.vol / (2 * std::sqrt(expiry_)) 
            + mkt.r * strike_ * std::exp(-mkt.r * expiry_) * normalCDF(- d2(mkt));
    }
}

double EuropeanOption::rho(const MarketData& mkt) const {
    if (isCall_) {
        return strike_ * expiry_ * std::exp(-mkt.r * expiry_) * normalCDF(d2(mkt));
    } else {
        return -strike_ * expiry_ * std::exp(-mkt.r * expiry_) * normalCDF(-d2(mkt));
    }
}


/** Volatality */
double EuropeanOption::impliedVolatality(double targetPrice, const MarketData& mkt, double tolerance, int maxIter) const {
    MarketData localMkt = mkt;
    localMkt.vol = 0.20;
    for (size_t i = 0; i < maxIter; ++i) {
        double fVolN = price(localMkt) - targetPrice;
        
        // Termination condition
        if (std::abs(fVolN) <= tolerance) {
            return localMkt.vol;
        }

        double currVega = vega(localMkt);

        if (currVega < 1e-8) {
            break;
        }

        // Recursive step
        localMkt.vol -= (fVolN / currVega);
    }
    return localMkt.vol;
}

int main() {
    EuropeanOption euCallOption = EuropeanOption(100, 1.0, true);
    EuropeanOption euPutOption = EuropeanOption(100, 1.0, false);
    
    MarketData mkt{90, 0.04, 0.2};
    // Check call put

    double C = euCallOption.price(mkt);
    double P = euPutOption.price(mkt);
    
    std::cout << "Call: " << C << std::endl;                          
    std::cout << "Put: " << P << std::endl;                          
    std::cout << "Parity Check (C - P): " << C - P << std::endl;                             
    std::cout << "Parity Target: " << mkt.S - 100 * std::exp(-mkt.r * 1.0) << std::endl;

    std::cout << "Call Gamma: " << euCallOption.gamma(mkt) << std::endl;
    std::cout << "Put Gamma: " << euPutOption.gamma(mkt) << std::endl;
    
    std::cout << "Implied Vol: " << euCallOption.impliedVolatality(80, mkt) << std::endl;
    return 0;
}