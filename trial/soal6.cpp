#include "monitoring.h"
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int N, K;
vector<int> A;
long long ans = 0;

// DFS untuk menjelajahi semua subsekuens valid
void dfs(int idx, vector<int>& seq) {
    if (seq.size() >= K) {
        ans = (ans + 1) % MOD;
    }

    for (int i = idx + 1; i < N; ++i) {
        if (seq.size() < 2 || A[i] >= seq[seq.size() - 1] + seq[seq.size() - 2]) {
            seq.push_back(A[i]);
            dfs(i, seq);
            seq.pop_back();
        }
    }
}

int main() {
    cin >> N >> K;
    A.resize(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    start_monitoring();

    for (int i = 0; i < N; ++i) {
        vector<int> seq;
        seq.push_back(A[i]);
        dfs(i, seq);
    }

    stop_monitoring();
    
    cout << ans << '\n';

    print_monitoring();
    return 0;
}
