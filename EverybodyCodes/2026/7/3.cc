#include "../utils.cc"

void solve() {
    vector<ll> startScore(101, 0);
    map<int, vi> adj;

    getInp([&](auto& in, int) {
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

            startScore[id] += energy;
            for(int con : conns) adj[id].pb(con);
    });

    ll best = -1;
    for(auto [startCloud, _] : adj) {

        set<int> dead;
        vector<ll> score = startScore;

        vii curr = {mp(startCloud, 10)};

        while(SZ(curr)) {
            vii next;
            set<int> nextDead = dead;

            for(auto [id, e] : curr) {
                if(dead.count(id)) continue;
                score[id] += e;
                if(score[id] >= 1000000) {
                    if(!nextDead.count(id)) {
                        nextDead.insert(id);
                        for (auto id2 : adj[id]) next.eb(id2, 10);
                    }
                } else if(e > 1) {
                    for (auto id2 : adj[id]) next.eb(id2, e - 1);
                }
            }

            curr = next;
            dead = nextDead;
        }

        ll res = 0;
        for(auto [id, _] : adj) if(!dead.count(id)) res += score[id];
        ckmax(best, res);

        cout << "cloud " << startCloud << ": " << res << endl;
    }

    cout << best << endl;
}

