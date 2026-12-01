class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        using ll = long long;

        ll A = a, B = b, C = c;
        ll ab  = A / gcd(A, B) * B;
        ll bc  = B / gcd(B, C) * C;
        ll ac  = A / gcd(A, C) * C;
        ll abc = ab / gcd(ab, C) * C;

        auto count = [&](ll x) -> ll {
            return x / A + x / B + x / C
                 - x / ab - x / bc - x / ac
                 + x / abc;
        };

        ll lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (count(mid) >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};