#include <cmath>
#include <iostream>
#include "european.hpp"


double normalCDF(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2));
}

// EuropeanOption::EuropeanOption(double strike, double expiry, bool isCall) {
//     this->strike_ = strike;
//     this->expiry_ = expiry;
//     this->isCall_ = isCall;
// }

double EuropeanOption::price(double S, double r, double vol) {
    /**
     * @brief Black-Scholes pricing model
     * https://www.investopedia.com/terms/b/blackscholes.asp
     * 
     */
    double d1 = (std::log(S / this->strike_) + (r + vol * vol / 2) * this->expiry_) / (vol * std::sqrt(this->expiry_)); // d+
    double d2 = d1 - vol * std::sqrt(this->expiry_);     // d-
    if (this->isCall_) {
        return S * normalCDF(d1) - normalCDF(d2) * this->strike_ * std::exp(-r * this->expiry_);
    } else {
        return normalCDF(-d2) * this->strike_ * std::exp(-r * this->expiry_) - S * normalCDF(-d1);
    }
};



// double blackScholesPut(double S, double K, double r, double vol, double T) {
//     /**
//      * @brief Black & Scholes European Call option
//      * S: current Stock, K: strike price, r: risk free rate, vol: sigma (volatality), T: Time to expiry
//      */
//     double d1 = (std::log(S / K) + (r + vol * vol / 2) * T) / (vol * std::sqrt(T));
//     double d2 = d1 - vol * std::sqrt(T);

//     return K * std::exp(-r * T) * normalCDF(-d2) - S * normalCDF(-d1);
// }

// double blackScholesCall(double S, double K, double r, double vol, double T) {
//     double d1 = (std::log(S / K) + (r + vol * vol / 2) * T) / (vol * std::sqrt(T));
//     double d2 = d1 - vol * std::sqrt(T);
//     return S * normalCDF(d1) - K * std::exp(-r * T) * normalCDF(d2);
// }

int main() {
    EuropeanOption euCallOption = EuropeanOption(100, 1.0, true);
    EuropeanOption euPutOption = EuropeanOption(100, 1.0, false);
    double C = euCallOption.price(90, 0.04, 0.2);
    double P = euPutOption.price(90, 0.04, 0.2);
    // C - P should equal S - K*e^(-rT)
    std::cout << C << std::endl;                          
    std::cout << P << std::endl;                          

    std::cout << C - P << std::endl;                             
    std::cout << 90 - 100 * std::exp(-0.04 * 1.0) << std::endl;
}