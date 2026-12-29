class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int N = 1 << n;
        vector<int> pre(n, 0);
        vector<long long> dp(N, LLONG_MIN);

        for (auto &e : edges)
            pre[e[1]] |= (1 << e[0]);

        dp[0] = 0;

        for (int mask = 0; mask < N; mask++) {
            if (dp[mask] == LLONG_MIN) continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; i++) {
                if (!(mask & (1 << i)) && 
                    (pre[i] & mask) == pre[i]) {
                    int next = mask | (1 << i);
                    dp[next] = max(dp[next], dp[mask] + 1LL * score[i] * pos);
                }
            }
        }

        return dp[N - 1];
    }
};