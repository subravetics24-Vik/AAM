#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int n, d;

vector<vector<int>> adj;
vector<vector<pair<int,int>>> paths;

vector<int> sub, par, best;
vector<bool> blocked;

void build(int src) {
    vector<int> nodes;
    stack<pair<int,int>> st;

    st.push({src, -1});

    while(!st.empty()) {
        auto [u, p] = st.top();
        st.pop();

        par[u] = p;
        nodes.push_back(u);

        for(int v : adj[u]) {
            if(v == p || blocked[v]) continue;
            st.push({v, u});
        }
    }

    for(int u : nodes)
        sub[u] = 1;

    for(int i = nodes.size()-1; i >= 0; i--) {
        int u = nodes[i];

        if(par[u] != -1)
            sub[par[u]] += sub[u];
    }

    int sz = nodes.size();
    int centroid = -1;

    for(int u : nodes) {
        int mx = sz - sub[u];

        for(int v : adj[u]) {
            if(blocked[v] || par[v] != u)
                continue;

            mx = max(mx, sub[v]);
        }

        if(mx <= sz/2) {
            centroid = u;
            break;
        }
    }

    stack<tuple<int,int,int>> s;
    s.push({centroid, -1, 0});

    while(!s.empty()) {
        auto [u, p, dist] = s.top();
        s.pop();

        paths[u].push_back({centroid, dist});

        for(int v : adj[u]) {
            if(v == p || blocked[v]) continue;

            s.push({v, u, dist+1});
        }
    }

    blocked[centroid] = true;

    for(int v : adj[centroid]) {
        if(!blocked[v])
            build(v);
    }
}

int query(int u) {
    int ans = INF;

    for(auto [c, dist] : paths[u])
        ans = min(ans, dist + best[c]);

    return ans;
}

void update(int u) {
    for(auto [c, dist] : paths[u])
        best[c] = min(best[c], dist);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> d;

    adj.resize(n+1);
    paths.resize(n+1);

    sub.resize(n+1);
    par.resize(n+1);

    best.assign(n+1, INF);
    blocked.assign(n+1, false);

    for(int i = 0; i < n-1; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> depth(n+1, 0);
    vector<int> parent(n+1, 0);

    stack<int> st;
    st.push(1);
    parent[1] = -1;

    while(!st.empty()) {
        int u = st.top();
        st.pop();

        for(int v : adj[u]) {
            if(v == parent[u]) continue;

            parent[v] = u;
            depth[v] = depth[u]+1;

            st.push(v);
        }
    }

    build(1);

    vector<int> nodes(n);
    iota(nodes.begin(), nodes.end(), 1);

    sort(nodes.begin(), nodes.end(), [&](int a, int b) {
        return depth[a] > depth[b];
    });

    vector<int> ans;

    for(int u : nodes) {
        if(query(u) >= d) {
            ans.push_back(u);
            update(u);
        }
    }

    cout << ans.size() << "\n";

    for(int u : ans)
        cout << u << " ";

    cout << "\n";

    return 0;
}