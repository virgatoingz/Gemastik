#include "monitoring.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>

using namespace std;

using ll = long long;

// P dan Q adalah biaya bom kecil dan besar
ll P, Q;
unordered_map<ll, ll> memo;

ll minCoins(ll x) {
    if (x == 0) return 0;
    if (x == 1) return 1;
    if (memo.count(x)) return memo[x];

    // Gunakan semua senapan
    ll res = x;

    // Jika bisa dibagi 2 → bom kecil
    if (x % 2 == 0) {
        res = min(res, P + minCoins(x / 2));
    } else {
        // coba kurangi dulu 1 (pakai peluru), baru bisa bom kecil
        res = min(res, 1 + P + minCoins(x / 2));
    }

    // Jika bisa dibagi 3 → bom besar
    if (x % 3 == 0) {
        res = min(res, Q + minCoins(x / 3));
    } else if (x % 3 == 1) {
        // Misal 10 → 9 (1 peluru), lalu bom besar
        res = min(res, 1 + Q + minCoins(x / 3));
    } else {
        // Misal 11 → 10 (1 peluru), → 9 (1 peluru) → bom besar
        res = min(res, 2 + Q + minCoins(x / 3));
    }

    memo[x] = res;
    return res;
}

int main() {
    int N;
    cin >> N >> P >> Q;
    
    memo.clear(); // <- pindahkan ke sini agar hanya dilakukan sekali sebelum seluruh kasus

    start_monitoring();

    while (N--) {
        ll A;
        cin >> A;
        cout << minCoins(A) << '\n';
    }

    stop_monitoring();
    print_monitoring();
    return 0;
}

