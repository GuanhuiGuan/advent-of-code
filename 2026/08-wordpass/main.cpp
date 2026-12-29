#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

constexpr int64_t OFFSET = 100000000000000;

std::string naive(const std::string& seed, int64_t pw_beg, int64_t pw_len)
{
    auto str = seed;
    int N = 1;
    while (str.size() <= pw_beg + pw_len) {
        auto sub = str.substr(N-1, N);
        reverse(sub.begin(), sub.end());
        str += sub;
        ++N;
    }
    return str.substr(pw_beg-1, pw_len);
}

/**
 * P(0-indexed) >= len(seed) + len(last N-1 groups) = L + N(N-1)/2 (N is 1-indexed)
 * N^2 - N - 2(P-L) <= 0
 * solve N = (1 + sqrt(1 + 8(P-L))) / 2 (adjust to offset rounding)
 * P's pos in group N is i = P - L - N(N-1)/2
 * its origin should be (N-1) + (N-1) - i = 2N - 2 - i
 * update P and iterate, until P < L
 */
std::string solve(const std::string& seed, int64_t pw_beg, int64_t pw_len, int64_t offset = 0)
{
    std::string ret;
    ret.reserve(pw_len);
    int64_t L = seed.size();
    int64_t P, N, i, q;
    for (int o = 0; o < pw_len; ++o) {
        P = offset + pw_beg - 1 + o;
        while (P >= L) {
            q = P - L;
            N = (1 + std::sqrt(1 + 8.0*q)) / 2;
            while (N*(N-1)/2 > q) --N;
            while ((N+1)*N/2 <= q) ++N;
            i = q - N*(N-1)/2;
            P = 2*N - 2 - i;

            // std::cout << P << ' ';
        }
        // std::cout << std::endl;
        ret += seed[P];
    }
    return ret;
}

/*
Seed: qwdbpkgr
Password start: 1614
Password length: 16
*/
int main(int argc, char* argv[])
{
    std::string seed = argc > 3 ? argv[1] : "abcde";
    int64_t pw_beg = argc > 3 ? std::stoll(argv[2]) : 60;
    int64_t pw_len = argc > 3 ? std::stoll(argv[3]) : 8;

    std::cout << naive(seed, pw_beg, pw_len) << std::endl;
    std::cout << solve(seed, pw_beg, pw_len, OFFSET) << std::endl;

    return 0;
}