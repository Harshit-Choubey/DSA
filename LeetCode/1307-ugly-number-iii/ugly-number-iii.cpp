
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = 1LL * a / gcd(a, b) * b;
        long long ac = 1LL * a / gcd(a, c) * c;
        long long bc = 1LL * b / gcd(b, c) * c;

        long long abc = ab / gcd(ab, (long long)c) * c;

        long long low = 1, high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long cnt = mid / a + mid / b + mid / c
                          - mid / ab - mid / ac - mid / bc
                          + mid / abc;

            if (cnt >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};
