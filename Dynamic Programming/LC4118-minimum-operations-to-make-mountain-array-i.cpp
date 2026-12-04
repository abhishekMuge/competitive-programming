#include <bits/stdc++.h>

using namespace std;



class Solution {
public:
    int minNumberOperations(vector<int>& nums) {

        int n = nums.size();

        if (n < 3)
            return -1;

        // Step 1: Define target height range
        int maxVal = *max_element(nums.begin(), nums.end());
        int H = maxVal + n;

        const long long INF = 1e18;

        // Step 2: Initialize DP tables
        vector<vector<long long>> left(
            n, vector<long long>(H + 1, INF)
        );

        vector<vector<long long>> right(
            n, vector<long long>(H + 1, INF)
        );

        // Step 3: Initialize left DP
        for (int h = 1; h <= H; h++) {
            left[0][h] = abs(nums[0] - h);
        }

        // Step 4: Build increasing sequences
        for (int i = 1; i < n; i++) {

            long long best = INF;

            for (int h = 1; h <= H; h++) {

                best = min(best, left[i - 1][h - 1]);

                left[i][h] =
                    best + abs(nums[i] - h);
            }
        }

        // Step 5: Initialize right DP
        for (int h = 1; h <= H; h++) {
            right[n - 1][h] = abs(nums[n - 1] - h);
        }

        // Step 6: Build decreasing sequences
        for (int i = n - 2; i >= 0; i--) {

            long long best = INF;

            for (int h = 1; h <= H; h++) {

                best = min(best, right[i + 1][h - 1]);

                right[i][h] =
                    best + abs(nums[i] - h);
            }
        }

        // Step 7: Find minimum cost for every peak
        long long answer = INF;

        for (int peak = 1; peak < n - 1; peak++) {

            for (int h = 1; h <= H; h++) {

                long long peakCost = abs(nums[peak] - h);

                long long totalCost =
                    left[peak][h] +
                    right[peak][h] -
                    peakCost;

                answer = min(answer, totalCost);
            }
        }

        return answer == INF ? -1 : (int)answer;
    }
};
