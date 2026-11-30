class Cashier {
private:
    int n;
    int discount;
    int customer_count;
    vector<int> price_map;

public:
    Cashier(int n, int discount, const vector<int>& products, const vector<int>& prices)
        : n(n), discount(discount), customer_count(0), price_map(201, 0) {
        for (size_t i = 0; i < products.size(); ++i) {
            price_map[products[i]] = prices[i];
        }
    }
    
    double getBill(const vector<int>& product, const vector<int>& amount) {
        ++customer_count;
        long long subtotal = 0;

        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += static_cast<long long>(amount[i]) * price_map[product[i]];
        }

        double total = static_cast<double>(subtotal);
        if (customer_count % n == 0) {
            total = total * (100.0 - discount) / 100.0;
        }

        return total;
    }
};
