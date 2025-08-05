#include "monitoring.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

// Hitung maksimum perbedaan antar dua elemen bersebelahan
int maxJump(const vector<int>& a) {
    int maxDiff = 0;
    for (int i = 1; i < a.size(); ++i) {
        maxDiff = max(maxDiff, abs(a[i] - a[i - 1]));
    }
    return maxDiff;
}

// Brute force untuk Gema dan Astik
void solveBruteForce(const vector<int>& heights, int &outMin, int &outMax) {
    vector<int> perm = heights;
    int minMaxJump = INT32_MAX;
    int maxMaxJump = 0;

    do {
        int diff = maxJump(perm);
        minMaxJump = min(minMaxJump, diff);
        maxMaxJump = max(maxMaxJump, diff);
    } while (next_permutation(perm.begin(), perm.end()));

    outMin = minMaxJump;
    outMax = maxMaxJump;
}

int main() {
    int N;
    cin >> N;
    vector<int> heights(N);
    for (int i = 0; i < N; ++i) {
        cin >> heights[i];
    }

    int minJump, maxJumpVal;
    start_monitoring();
    if (N <= 8) {
        solveBruteForce(heights, minJump, maxJumpVal);
    } else {
        cout << "N terlalu besar untuk brute force" << endl;
        stop_monitoring();
        print_monitoring();
        return 0;
    }
    stop_monitoring();

    // Print hasil setelah monitoring selesai
    cout << minJump << endl;  // Gema
    cout << maxJumpVal << endl;  // Astik

    print_monitoring();
    return 0;
}
