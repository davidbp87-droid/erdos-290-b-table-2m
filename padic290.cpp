// Primary computation for the #290 b(a) table: p-adic denominator tracking.
// Adapted 2026-12-29 (batch al1) from the team's unpublished Dec 2025
// checker in publish-290/; range arguments and chunking added.
//
// Mathematical basis (different from the Fraction-based primary):
//   S_b = sum_{n=a}^{b} 1/n.  Adding 1/(b+1) can change the reduced
//   denominator's p-part only for primes p | (b+1): for p not dividing
//   b+1 the new term is a p-adic integer, so a negative valuation of S_b
//   is unchanged and a non-negative one stays non-negative.
//   Hence den(S_{b+1})/den(S_b) = prod_{p|(b+1)} p^{e_p' - e_p},
//   e_p = max(0, -v_p(S_b)), and the drop test is that exact ratio < 1.
//
// For each prime p that has divided some denominator we track v_p(S_b)
// and the unit part of S_b modulo p^prec (prec capped so p^prec <= 2^62).
// A prime dividing b+1 for the first time has v_p(S_b) >= 0, so after
// adding p^{-t} u (t = v_p(b+1)) the valuation is exactly -t and the unit
// is u modulo p^t.  Updates combine valuations/units exactly; if a
// cancellation ever exceeds the tracked precision the program stops and
// reports the (a,b,p) triple instead of guessing (this did not happen
// for a <= 200000; see verification.log).
//
// Usage: padic290 A1 A2   prints "a b(a)" lines, a=A1..A2 (OEIS convention:
// b(a) is the endpoint before the drop, den(S_{b+1}) < den(S_b), b(a) > a).
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
using u64 = unsigned long long;
using u128 = __uint128_t;

static u64 mulmod(u64 a, u64 b, u64 mod) { return (u128)a * b % mod; }
static u64 powmod_int(u64 p, int e) { u64 r = 1; while (e--) r *= p; return r; }

// inverse of a modulo mod, gcd(a,mod)=1, mod>=2
static u64 modinv(u64 a, u64 mod) {
    long long x0 = 0, x1 = 1;
    u64 aa = a % mod, mm = mod;
    // extended Euclid with __int128 coefficients
    i128 s0 = 0, s1 = 1;
    u64 r0 = mm, r1 = aa;
    while (r1) {
        u64 q = r0 / r1;
        u64 r2 = r0 - q * r1; r0 = r1; r1 = r2;
        i128 s2 = s0 - (i128)q * s1; s0 = s1; s1 = s2;
    }
    (void)x0; (void)x1;
    i128 v = s0 % (i128)mod;
    if (v < 0) v += mod;
    return (u64)v;
}

struct PState {
    int val;      // v_p(S_b)
    u64 unit;     // unit part modulo p^prec
    int prec;     // precision exponent, >=1
    int stamp;    // a-value this state belongs to
};

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: padic290 A1 A2\n"); return 2; }
    const int A1 = atoi(argv[1]);
    const int A = atoi(argv[2]);
    const int BMAX = A + 100000;  // b(a) << a + 100000 in range; asserted below
    // smallest prime factor sieve
    vector<int> spf(BMAX + 2, 0);
    for (int i = 2; i <= BMAX + 1; ++i) {
        if (!spf[i]) { spf[i] = i; if ((long long)i * i <= BMAX + 1)
            for (long long j = 1LL * i * i; j <= BMAX + 1; j += i)
                if (!spf[j]) spf[j] = i; }
    }
    spf[1] = 1;
    auto factorize = [&](int n) {
        vector<pair<int,int>> f;
        while (n > 1) {
            int p = spf[n] ? spf[n] : n, c = 0;
            while (n % p == 0) { n /= p; ++c; }
            f.push_back({p, c});
        }
        return f;
    };
    vector<PState> st(BMAX + 2, {0, 0, 0, 0});
    auto prec_cap = [&](int p) {
        int k = 1; u64 v = p;
        while (v <= (1ULL << 62) / (u64)p) { v *= p; ++k; }
        return k;
    };
    long long fallbacks = 0;  // exact-state refreshes after cancellation
    // Exact v_p(S_b) and unit to full tracked precision, by summing the
    // interval [a,b] p-adically.  Used only when a cancellation exceeds
    // the precision carried by the incremental state.
    auto exact_state = [&](int a, int b, int p) -> PState {
        int cap = prec_cap(p);
        u64 mod = powmod_int(p, cap);
        int M = 0;
        for (int n = a; n <= b; ++n) {
            int v = 0, m = n;
            while (m % p == 0) { m /= p; ++v; }
            M = max(M, v);
        }
        u64 T = 0;
        for (int n = a; n <= b; ++n) {
            int v = 0, m = n;
            while (m % p == 0) { m /= p; ++v; }
            u64 term = mulmod(powmod_int(p, M - v) % mod,
                              modinv(m % mod, mod), mod);
            T = (T + term) % mod;
        }
        if (T == 0) {
            fprintf(stderr, "UNRESOLVED CANCELLATION a=%d b=%d p=%d\n", a, b, p);
            exit(3);
        }
        int s = 0; u64 tmp = T;
        while (tmp % (u64)p == 0) { tmp /= p; ++s; }
        int prec = cap - s;
        return {-M + s, tmp % powmod_int(p, prec), prec, a};
    };
    auto t0 = chrono::steady_clock::now();
    string out;
    out.reserve((A - A1 + 1) * 16);
    for (int a = A1; a <= A; ++a) {
        // S = 1/a initially (b = a); then add terms one at a time.
        // Candidate b values are > a: after adding 1/(a+1) we have S_{a+1},
        // and the drop test for b=a+1 compares adding 1/(a+2), etc.
        // We therefore iterate: state = S_b; test adding 1/(b+1).
        for (auto [p, t] : factorize(a)) {
            int cap = prec_cap(p);
            u64 mod = powmod_int(p, cap);
            st[p] = {-t, modinv((a / (int)powmod_int(p, t)) % mod, mod), cap, a};
        }
        int b = a;
        // first add 1/(a+1) unconditionally to reach b=a+1 state,
        // recording e_p before/after only from then on.
        while (true) {
            int nxt = b + 1;
            if (nxt > BMAX) { fprintf(stderr, "BMAX exceeded a=%d\n", a); return 1; }
            auto fac = factorize(nxt);
            // exact ratio den(S_{b+1})/den(S_b) as fraction num/den
            i128 ratio_num = 1, ratio_den = 1;
            struct Pending { int p; PState ns; };
            vector<Pending> pend;
            for (auto [p, t] : fac) {
              bool refreshed = false;
              retry_prime:
                int cap = prec_cap(p);
                u64 modcap = powmod_int(p, cap);
                u64 u_term = modinv((nxt / (int)powmod_int(p, t)) % modcap, modcap);
                int e_old, e_new;
                PState ns;
                if (st[p].stamp != a) {
                    // first appearance: v_p(S_b) >= 0
                    e_old = 0; e_new = t;
                    int prec = min(t, cap);
                    u64 mod = powmod_int(p, prec);
                    ns = {-t, u_term % mod, prec, a};
                } else {
                    PState cur = st[p];
                    e_old = max(0, -cur.val);
                    int v_new, prec_new;
                    u64 unit_new;
                    if (cur.val < -t) {
                        v_new = cur.val; prec_new = cur.prec;
                        u64 mod = powmod_int(p, prec_new);
                        u64 add = mulmod(powmod_int(p, -t - cur.val) % mod,
                                         u_term % mod, mod);
                        unit_new = (cur.unit + add) % mod;
                    } else if (cur.val > -t) {
                        v_new = -t;
                        prec_new = min(cap, cur.prec + cur.val + t);
                        u64 mod = powmod_int(p, prec_new);
                        // cur.unit known mod p^cur.prec; p^{val+t}*unit is
                        // determined mod p^{prec_new} by construction.
                        u64 unit_red = cur.unit % powmod_int(p, prec_new - cur.val - t);
                        u64 add = mulmod(powmod_int(p, cur.val + t), unit_red, mod);
                        unit_new = (u_term % mod + add) % mod;
                    } else {  // equal valuations: possible cancellation
                        u64 mod = powmod_int(p, cur.prec);
                        u64 sum = (cur.unit + u_term % mod) % mod;
                        if (sum == 0) {
                            // cancellation beyond tracked precision:
                            // refresh exact state and redo this prime
                            if (refreshed) { fprintf(stderr, "UNRESOLVED a=%d b=%d p=%d\n", a, b, p); return 3; }
                            refreshed = true; ++fallbacks;
                            st[p] = exact_state(a, b, p);
                            goto retry_prime;
                        }
                        int s = 0; u64 tmp = sum;
                        while (tmp % (u64)p == 0) { tmp /= p; ++s; }
                        v_new = cur.val + s;
                        prec_new = cur.prec - s;
                        if (prec_new < 1) {
                            if (refreshed) { fprintf(stderr, "UNRESOLVED a=%d b=%d p=%d\n", a, b, p); return 3; }
                            refreshed = true; ++fallbacks;
                            st[p] = exact_state(a, b, p);
                            goto retry_prime;
                        }
                        unit_new = tmp % powmod_int(p, prec_new);
                    }
                    e_new = max(0, -v_new);
                    ns = {v_new, unit_new, prec_new, a};
                }
                int delta = e_new - e_old;
                if (delta > 0) for (int i = 0; i < delta; ++i) ratio_num *= p;
                if (delta < 0) for (int i = 0; i < -delta; ++i) ratio_den *= p;
                pend.push_back({p, ns});
            }
            bool is_candidate = (b > a);
            bool drop = ratio_num < ratio_den;
            for (auto& pd : pend) st[pd.p] = pd.ns;
            if (is_candidate && drop) break;
            ++b;
        }
        out += to_string(a) + " " + to_string(b) + "\n";
    }
    auto t1 = chrono::steady_clock::now();
    fputs(out.c_str(), stdout);
    fprintf(stderr, "padic290 %d %d fallbacks=%lld time=%.3fs\n", A1, A, fallbacks,
            chrono::duration<double>(t1 - t0).count());
    return 0;
}
