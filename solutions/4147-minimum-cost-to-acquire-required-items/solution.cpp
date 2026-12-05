class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long c1 = cost1, c2 = cost2, cb = costBoth;
        long long n1 = need1, n2 = need2;

        auto eval = [&](long long k) -> long long {
            long long rem1 = max(0LL, n1 - k);
            long long rem2 = max(0LL, n2 - k);
            return k * cb + rem1 * c1 + rem2 * c2;
        };

        long long low = min(n1, n2);
        long long high = max(n1, n2);

        return min({eval(0), eval(low), eval(high)});
    }
};
