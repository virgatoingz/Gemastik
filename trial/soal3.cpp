#include "monitoring.h"
#include <iostream>
#include <deque>
#include <unordered_map>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    deque<int> stack;
    unordered_map<int, deque<int>::iterator> pos;

    start_monitoring();
    // Baca kartu awal
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        stack.push_back(x);
    }

    // Inisialisasi posisi awal
    for (auto it = stack.begin(); it != stack.end(); ++it) {
        pos[*it] = it;
    }

    // Jalankan semua operasi
    for (int i = 0; i < K; ++i) {
        string op;
        int num;
        cin >> op >> num;

        if (op == "A") {
            // Tambah di depan
            stack.push_front(num);
            pos[num] = stack.begin();
        } else if (op == "G") {
            auto it = pos[num];

            // Jika bukan paling atas
            if (it != stack.begin()) {
                // Pindahkan kartu dari it sampai akhir ke depan
                deque<int> temp(it, stack.end());
                stack.erase(it, stack.end());

                // Masukkan ke depan
                for (auto rit = temp.rbegin(); rit != temp.rend(); ++rit) {
                    stack.push_front(*rit);
                }
            }

            // Perbarui posisi
            pos.clear();
            for (auto it2 = stack.begin(); it2 != stack.end(); ++it2) {
                pos[*it2] = it2;
            }
        }
    }

    // Output akhir
    cout << stack.size() << '\n';
    for (auto x : stack) {
        cout << x << ' ';
    }
    cout << '\n';

    stop_monitoring();
    print_monitoring();
    return 0;
}
