#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int MAXN = 200000 + 5;
const int LOG = 19;

int N, Q;
vector<int> adj[MAXN];
int up[MAXN][LOG];
int depthArr[MAXN];
int tin[MAXN], tout[MAXN], timerDFS = 0;

void dfs(int v, int p) {
    tin[v] = ++timerDFS;
    up[v][0] = p;
    for (int i = 1; i < LOG; ++i) up[v][i] = up[ up[v][i-1] ][i-1];
    for (int to : adj[v]) if (to != p) {
        depthArr[to] = depthArr[v] + 1;
        dfs(to, v);
    }
    tout[v] = ++timerDFS;
}

int lca(int a, int b) {
    if (tin[a] <= tin[b] && tout[a] >= tout[b]) return a;
    if (tin[b] <= tin[a] && tout[b] >= tout[a]) return b;
    for (int i = LOG - 1; i >= 0; --i) {
        int anc = up[a][i];
        if (!(tin[anc] <= tin[b] && tout[anc] >= tout[b]))
            a = anc;
    }
    return up[a][0];
}

vector<int> vtNodes;
vector<pair<int, int>> vtAdj[MAXN]; 
long long nodeVal[MAXN]; 

// Time Complexity: O(N log N) for preprocessing, O(K log K) per query where K is set size.
// Space Complexity: O(N log N) for binary lifting table.
long long solve() {
    int K; cin >> K;
    vector<int> queryNodes(K);
    for (int i = 0; i < K; i++) cin >> queryNodes[i];

    if (K < 2) return 0;

    auto cmp = [&](int a, int b) { return tin[a] < tin[b]; };
    sort(queryNodes.begin(), queryNodes.end(), cmp);

    vector<int> all = queryNodes;
    for (int i = 0; i < K - 1; i++) {
        all.push_back(lca(queryNodes[i], queryNodes[i+1]));
    }
    sort(all.begin(), all.end(), cmp);
    all.erase(unique(all.begin(), all.end()), all.end());

    for (int v : all) {
        vtAdj[v].clear();
        nodeVal[v] = 0;
    }
    for (int v : queryNodes) nodeVal[v] = v;

    vector<int> st;
    for (int v : all) {
        while (!st.empty() && !(tin[st.back()] <= tin[v] && tout[st.back()] >= tout[v])) {
            st.pop_back();
        }
        if (!st.empty()) {
            vtAdj[st.back()].push_back({v, depthArr[v] - depthArr[st.back()]});
        }
        st.push_back(v);
    }

    long long totalAns = 0;
    // The expression is sum of (u * v * dist(u, v)). 
    // dist(u, v) = depth(u) + depth(v) - 2*depth(LCA).
    // The formula can be rewritten as: sum(u*v*depth(u)) + sum(u*v*depth(v)) - 2*sum(u*v*depth(LCA)).
    // Below we use DP on the Virtual Tree to calculate contributions of each edge or node.
    
    struct DP {
        long long sum_u;      // sum of u in subtree
        long long sum_u_depth; // sum of u * depth(u) in subtree
    };

    function<DP(int)> dfsVT = [&](int u) -> DP {
        long long s_u = nodeVal[u];
        long long s_ud = (nodeVal[u] * depthArr[u]) % MOD;
        
        for (auto& edge : vtAdj[u]) {
            int v = edge.first;
            DP res = dfsVT(v);
            
            // Contribution of pairs (x, y) where x is in current accumulated subtree and y is in child v's subtree
            // dist(x, y) = depth(x) + depth(y) - 2 * depth(u)
            long long term1 = (s_ud * res.sum_u) % MOD;
            long long term2 = (s_u * res.sum_u_depth) % MOD;
            long long term3 = (2LL * depthArr[u]) % MOD;
            term3 = (term3 * ((s_u * res.sum_u) % MOD)) % MOD;
            
            long long current_pair_sum = (term1 + term2 - term3 + MOD) % MOD;
            totalAns = (totalAns + current_pair_sum) % MOD;

            s_u = (s_u + res.sum_u) % MOD;
            s_ud = (s_ud + res.sum_u_depth) % MOD;
        }
        return {s_u, s_ud};
    };

    dfsVT(all[0]);
    return totalAns;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N >> Q)) return 0;
    for (int i = 0; i < N - 1; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1, 1);

    while (Q--) {
        // Fixed the logic: The previous approach calculated sum of distances, 
        // but the problem asks for sum of (u * v * dist(u, v)).
        // Using DP on the Virtual Tree to track sum of node values and sum of (node * depth).
        cout << solve() << "\n";
    }
    return 0;
}


// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna