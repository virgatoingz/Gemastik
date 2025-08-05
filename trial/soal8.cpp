#include "monitoring.h"
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 105;
vector<int> adj[MAXN];
bool visited[MAXN];
int groupSize[MAXN];

int dfs(int u) {
    visited[u] = true;
    int size = 1;
    for (int v : adj[u]) {
        if (!visited[v]) {
            size += dfs(v);
        }
    }
    return size;
}

int main() {
    int N, M;
    cin >> N >> M;

    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    start_monitoring();

    vector<int> componentSizes;
    for (int i = 1; i <= N; ++i) {
        if (!visited[i]) {
            int size = dfs(i);
            componentSizes.push_back(size);
        }
    }

    // Hitung jumlah peserta yang sendirian
    int solo = 0;
    vector<int> groups;
    for (int size : componentSizes) {
        if (size == 1) solo++;
        else groups.push_back(size);
    }

    int kendaraan = groups.size();

    if (solo == 1) {
        kendaraan += 0; // satu orang ditambahkan ke kendaraan paling kecil
    } else if (solo > 1) {
        kendaraan += 1; // semua orang sendirian disatukan dalam satu kendaraan
    }

    stop_monitoring();

    cout << kendaraan << endl;

    print_monitoring();

    return 0;
}
