#include "monitoring.h"
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    long long L;
    cin >> N >> L;

    vector<int> B(N);
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }

    start_monitoring();

    vector<long long> parts = {L};

    for (int i = 0; i < N; ++i) {
        int idx = B[i] - 1; // 1-based to 0-based index
        long long val = parts[idx];
        long long half = val / 2;

        // Replace element at idx with two halves
        parts.erase(parts.begin() + idx);
        parts.insert(parts.begin() + idx, {half, half});
    }

    stop_monitoring();

    for (int i = 0; i < parts.size(); ++i) {
        cout << parts[i];
        if (i != parts.size() - 1) cout << " ";
    }
    cout << endl;

    print_monitoring();

    return 0;
}
