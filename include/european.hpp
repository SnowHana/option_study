class EuropeanOption {
    public:
        EuropeanOption(double strike, double expiry, bool isCall) 
        : strike_(strike), expiry_(expiry), isCall_(isCall) {}

        double price(double S, double r, double vol);

        double delta(double S, double r, double vol);

    private:
        double strike_;
        double expiry_;
        bool isCall_;
};