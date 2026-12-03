class Solution {
    static constexpr int MOD = 1e9 + 7;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int countAnagrams(string s) {
        int n = s.size();
        vector<long long> fact(n + 1, 1), invFact(n + 1, 1);

        for (int i = 1; i <= n; ++i) {
            fact[i] = (fact[i - 1] * i) % MOD;
        }

        invFact[n] = modPow(fact[n], MOD - 2);
        for (int i = n - 1; i >= 1; --i) {
            invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
        }

        long long ans = 1;
        stringstream ss(s);
        string word;

        while (ss >> word) {
            int freq[26] = {0};
            for (char c : word) {
                freq[c - 'a']++;
            }

            long long ways = fact[word.size()];
            for (int count : freq) {
                if (count > 1) {
                    ways = (ways * invFact[count]) % MOD;
                }
            }
            ans = (ans * ways) % MOD;
        }

        return static_cast<int>(ans);
    }
};