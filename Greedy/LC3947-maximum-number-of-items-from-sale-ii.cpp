
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxNumberOfItems(
        vector<vector<int>>& items,
        int budget
    ) {
        int n = items.size();

        // STEP 1: Calculate frequency of each factor.
        vector<int> freq(n + 1, 0);

        long long minPrice = LLONG_MAX;

        for (const auto& item : items) {
            int factor = item[0];
            int price = item[1];

            freq[factor]++;

            minPrice = min(
                minPrice,
                (long long)price
            );
        }

        // STEP 2: Calculate free-item opportunities.
        vector<int> gain(n + 1, 0);

        for (int factor = 1; factor <= n; factor++) {

            int count = 0;

            for (int multiple = factor;
                 multiple <= n;
                 multiple += factor) {

                count += freq[multiple];
            }

            // Exclude the item itself.
            gain[factor] = count - 1;
        }

        // STEP 3: Identify beneficial boosted purchases.
        vector<pair<int, int>> deals;

        for (const auto& item : items) {

            int factor = item[0];
            int price = item[1];

            if (gain[factor] > 0 &&
                (long long)price < 2 * minPrice) {

                deals.push_back({
                    price,
                    gain[factor]
                });
            }
        }

        // STEP 4: Sort boosted purchases by price.
        sort(deals.begin(), deals.end());

        long long remainingBudget = budget;
        long long answer = 0;

        for (const auto& [price, count] : deals) {

            if (remainingBudget < price)
                break;

            long long canBuy = min(
                (long long)count,
                remainingBudget / price
            );

            remainingBudget -= canBuy * price;

            answer += canBuy * 2;
        }

        // STEP 5: Purchase regular units.
        answer += remainingBudget / minPrice;

        return answer;
    }
};
