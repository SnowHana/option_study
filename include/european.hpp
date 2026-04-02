#pragma once

struct MarketData {
    double S;   // Current stock price
    double r;   // Risk free interest rate (ie. Bank interest)
    double vol; // Volatality (Sigma)
};

class EuropeanOption {
    public:
        EuropeanOption(double strike, double expiry, bool isCall) 
        : strike_(strike), expiry_(expiry), isCall_(isCall) {}

        // Getter
        double getExpiry() const { return expiry_; }
        double getStrike() const { return strike_; }
        bool getIsCall() const { return isCall_; }

        double price(const MarketData& mkt) const;
        double payOff(double S_Terminal) const;
        // Greeks
        double delta(const MarketData& mkt) const;
        double gamma(const MarketData& mkt) const;
        double vega(const MarketData& mkt) const;
        double theta(const MarketData& mkt) const;
        double rho(const MarketData& mkt) const;

        // Volatality Calculation
        double impliedVolatality(double targetPrice, const MarketData& mkt, double tolerance = 1e-4, int maxIter = 100) const;
    private:
        double strike_;
        double expiry_;
        bool isCall_;
        double d1(const MarketData& mkt) const;
        double d2(const MarketData& mkt) const;
};