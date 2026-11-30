#include <bits/stdc++.h>

using namespace std;


class Cashier {
    unordered_map<int, int> prices_;
    int n_, discount_;
    int cust_id;

public:
    
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        :n_(n), discount_(discount), cust_id(0)
    {
        for(int i = 0; i < products.size(); i++) {
            prices_[products[i]] = prices[i]; 
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++cust_id;

        double payment = 0;
        for(int i = 0; i < product.size(); i++) {
            payment += prices_[product[i]] * amount[i];
        }
        if(cust_id % n_ == 0) {
            payment -= payment * discount_ / 100;
        }
        return payment;
    }
};
