#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct triple {
    int start, end, value;
};

void take_edges() {
    int n, m;
    if (!(cin >> n >> m)) return;

    vector<triple> edge(m);
    for (int i = 0; i < m; i++) {
        cin >> edge[i].start >> edge[i].end >> edge[i].value;
    }

    vector<long long> dist(n, LLONG_MAX);
    vector<int> parent(n, -1);
    dist[0] = 0;

    for (int i = 1; i <= n - 1; i++) {
        for (int j = 0; j < m; j++) {
            if (dist[edge[j].start] != LLONG_MAX) {
                if (dist[edge[j].start] + edge[j].value < dist[edge[j].end]) {
                    dist[edge[j].end] = dist[edge[j].start] + edge[j].value;
                    parent[edge[j].end] = edge[j].start;
                }
            }
        }
    }

   
    bool has_cycle = false;
    for (int j = 0; j < m; j++) {
        if (dist[edge[j].start] != LLONG_MAX &&
            dist[edge[j].start] + edge[j].value < dist[edge[j].end]) {
            has_cycle = true;
            break;
        }
    }

    if (has_cycle) {
        cout << "NC" << endl;
        return;
    }

    if (dist[n - 1] == LLONG_MAX) {
        cout << "I" << endl;
        return;
    }

    cout << dist[n - 1] << endl;

    vector<int> path;
    for (int v = n - 1; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    for (int i = (int)path.size() - 1; i >= 0; i--) {
        cout << path[i];
        if (i > 0) cout << " "; 
    }
    cout << endl;
}

int main() {
    int z;
    if (!(cin >> z)) return 0;
    while (z--) {
        take_edges();
    }
    return 0;
}