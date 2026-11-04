#include "../utils.cc"

map<int, vi> adj;
ll res = 0;

void dfs(int id, int energy) {
    if(!energy) return;

    res += energy;
    for (int c : adj[id]) dfs(c, energy - 1);
}

void solve() {
    int startCloud = -1;
    int maxConns = -1;

    getInp([&](auto& in, int i) {
            char c;
            int id, energy, conn;
            vi conns;
            in >> c >> c >> c >> id
               >> c >> c >> c >> c >> c >> c >> c >> c >> energy
               >> c >> c >> c >> c >> c >> c >> c >> c >> c >> c >> c >> c >> c;
            do {
                in >> conn;
                conns.pb(conn);
            } while (in >> c); 

            res += energy;
            if(ckmax(maxConns, SZ(conns))) startCloud = id;
            for(int con : conns) adj[id].pb(con);
    });

    dfs(startCloud, 10);
    cout << res << endl;
}

