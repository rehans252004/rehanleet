class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    int priceMap[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        memset(priceMap, 0, sizeof(priceMap));
        
        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double total = 0.0;
        
        for (int i = 0; i < product.size(); i++) {
            total += priceMap[product[i]] * amount[i];
        }
        
        if (customerCount % n == 0) {
            total *= (100.0 - discount) / 100.0;
        }
        
        return total;
    }
};
