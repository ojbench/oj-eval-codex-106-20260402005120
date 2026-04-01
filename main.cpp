#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    if (!(cin >> n >> k)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Root at 1; build parent and order using iterative DFS to avoid recursion limits.
    int root = 1;
    vector<int> parent(n + 1, -1);
    parent[root] = 0;
    vector<int> order; order.reserve(n);
    vector<int> st; st.reserve(n); st.push_back(root);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) if (v != parent[u]) { parent[v] = u; st.push_back(v); }
    }

    // Subtree sizes
    vector<int> sub(n + 1, 1);
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        for (int v : adj[u]) if (parent[v] == u) sub[u] += sub[v];
    }

    vector<int> ok; ok.reserve(n);
    for (int u = 1; u <= n; ++u) {
        long long mx = 0;
        for (int v : adj[u]) {
            if (parent[v] == u) mx = max<long long>(mx, sub[v]);
            else if (parent[u] == v) mx = max<long long>(mx, n - sub[u]);
        }
        if (mx <= k) ok.push_back(u);
    }

    if (ok.empty()) { cout << "None\n"; return 0; }
    sort(ok.begin(), ok.end(), greater<int>());
    for (size_t i = 0; i < ok.size(); ++i) {
        if (i) cout << ' ';
        cout << ok[i];
    }
    cout << '\n';
    return 0;
}
