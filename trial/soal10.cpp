#include "monitoring.h"
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    long long A, B, C, D;
    cin >> A >> B >> C >> D;

    start_monitoring();

    long long days = 0;

    // 1. Makan semua lumpia daging dulu
    days += A / 3;
    int rem = A % 3;

    if (rem > 0) {
        int fill = min((int)B, 3 - rem);
        B -= fill;
        days++; // Hari terakhir daging bisa diisi ayam
    }

    // 2. Makan semua lumpia ayam
    days += B / 3;
    rem = B % 3;
    if (rem > 0) {
        days++; // Sisa ayam di hari terakhir
    }

    // 3. Makan lumpia udang dan ikan (tidak bisa dimakan di hari yang sama)
    while (C > 0 || D > 0) {
        if (C >= D) {
            int take = min(3LL, C);
            C -= take;
        } else {
            int take = min(3LL, D);
            D -= take;
        }
        days++;
    }

    stop_monitoring();
    cout << days << endl;

    print_monitoring();
    return 0;
}
