class Solution {
public:
    int flipLights(int n, int presses) {
        set<int> ans;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);
            if (cnt > presses || (presses - cnt) % 2) continue;

            int x = 0;
            for (int i = 0; i < min(n, 6); i++) {
                int v = 1;
                if (mask & 1) v ^= 1;
                if ((mask & 2) && (i + 1) % 2 == 0) v ^= 1;
                if ((mask & 4) && (i + 1) % 2 == 1) v ^= 1;
                if ((mask & 8) && i % 3 == 0) v ^= 1;
                x |= v << i;
            }
            ans.insert(x);
        }

        return ans.size();
    }
};