class Cashier {
    int n, discount, count;
    vector<int> price; // price[id] = price of product with that id

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount), count(0), price(201, 0) {
        for (int i = 0; i < (int)products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;

        long long bill = 0;
        for (int i = 0; i < (int)product.size(); i++) {
            bill += 1LL * price[product[i]] * amount[i];
        }

        if (count % n == 0) {
            return bill * (100 - discount) / 100.0;
        }
        return (double)bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product, amount);
 */