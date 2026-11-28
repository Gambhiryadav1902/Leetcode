
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        long long minPrice = LLONG_MAX;
        vector<int> freq(n + 1, 0);

        for (auto &item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Count items having factors divisible by f
        vector<int> multiples(n + 1, 0);

        for (int f = 1; f <= n; f++) {
            for (int j = f; j <= n; j += f) {
                multiples[f] += freq[j];
            }
        }

        vector<pair<long long, long long>> v;

        for (auto &item : items) {
            long long price = item[1];
            long long freeCount = multiples[item[0]] - 1;

            v.push_back({price, freeCount});
        }

        sort(v.begin(), v.end());

        long long remaining = budget;
        long long bonusCopies = 0;

        for (auto &[price, capacity] : v) {
            if (price > 2 * minPrice)
                break;

            long long take = min(capacity, remaining / price);

            bonusCopies += take;
            remaining -= take * price;

            if (take < capacity)
                break;
        }

        long long normalCopies = remaining / minPrice;

        return 2 * bonusCopies + normalCopies;
    }
};
