#include "monitoring.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;

    vector<int> B(N), J(N);
    for (int &x : B) cin >> x;
    for (int &x : J) cin >> x;

    start_monitoring();

    int maxProfit = INT_MIN;
    int maxSell = J[N - 1]; // Harga jual terakhir
    
    // Traversal mundur, dari N-2 sampai 0
    for (int i = N - 2; i >= 0; --i) {
        // Cek apakah bisa jual di masa depan
        if (i + 2 < N) {
            maxProfit = max(maxProfit, maxSell - B[i]);
        }
        // Update max harga jual untuk i sebelumnya
        if (i + 2 < N) {
            maxSell = max(maxSell, J[i + 2]);
        }
    }

    if (maxProfit > 0)
        cout << maxProfit << endl;
    else
        cout << "tidak mungkin" << endl;

    stop_monitoring();
    print_monitoring();
    return 0;
}
