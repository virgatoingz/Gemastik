#include "monitoring.h"
#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;

// Function to generate the next combination with k bits set
u64 next_combination(u64 x) {
    u64 smallest = x & -x;
    u64 ripple = x + smallest;
    u64 new_bits = (((ripple ^ x) >> 2) / smallest);
    return ripple | new_bits;
}

int main() {
    u64 N;
    cin >> N;
    N--; // karena kombinasi pertama adalah index ke-0

    int k = 30;
    u64 comb = (1ULL << k) - 1; // bit pattern with 30 lowest bits set

    start_monitoring();

    while (N--) {
        comb = next_combination(comb);
    }

    stop_monitoring();

    cout << comb << "\n";
    print_monitoring();
    
    return 0;
}
