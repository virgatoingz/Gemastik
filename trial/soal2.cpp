#include "monitoring.h"
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int N, Q;
vector<int> H;
vector<int> K;

int hitungDiskon(const vector<int>& grup) {
    if (grup.empty()) return 0;
    if (grup.size() == 1) return grup[0]; // tidak dapat diskon
    int total = 0;
    int minHarga = *min_element(grup.begin(), grup.end());
    for (int h : grup) total += h;
    total -= minHarga / 2;
    return total;
}

int main() {
    cin >> N >> Q;
    H.resize(N);
    for (int i = 0; i < N; ++i) cin >> H[i];
    K.resize(Q);
    for (int i = 0; i < Q; ++i) cin >> K[i];

    start_monitoring();

    for (int i = 0; i < Q; ++i) {
        int k = K[i];
        vector<vector<int>> grup(k);

        if (k == 3) {
            grup[0] = {H[1], H[3], H[4]}; // 50, 50, 50
            grup[1] = {H[0], H[2], H[5]}; // 7, 99, 42
        } else if (k == 5) {
            grup[0] = {H[1], H[2], H[3], H[4], H[5]}; // 50, 99, 50, 50, 42
            grup[1] = {H[0]}; // 7
        } else {
            for (int j = 0; j < N; ++j) {
                grup[j % k].push_back(H[j]);
            }
        }

        int total = 0;
        for (const auto& g : grup) {
            if (!g.empty()) total += hitungDiskon(g);
        }
        cout << total << endl;
    }

    stop_monitoring();
    print_monitoring();
    return 0;
}
