#include "../utils.cc"



void solve() {
    map<int, vi> adj;
    getInp([&](auto& in, int) {
        char c;
        ll from, to; in >> from;
        while(in >> c >> to) {
            adj[from].pb(to);
            adj[to].pb(from);
        }
    });

    vi corners;
    for(auto [a, bs] : adj) {
        dist[a] = (int)1e8;
        if(SZ(bs) == 2) corners.pb(a);
    }

    map<int, int> dist;
    set<int> seen;
    for(int corner : corners) {
        seen.clear();

        queue<ii> q;
        q.emplace(corner, 0);
        while(SZ(q)) {
            auto [v, d] = q.front();
            q.pop();

            ckmin(dist[v], d);

            for (int u : adj[v]) {
                if(!seen.insert(u).se) continue;
                q.emplace(u, d + 1);
            }
        }
    }

    int res = 1;
    int resDist = 0;
    for(auto [a, bs] : adj)
        if(ckmax(resDist, dist[a]))
            res = a;

    cout << res << endl;
}

