#include "../utils.cc"
#include <cassert>

#undef endl

map<int, vi> adj;
map<int, int> dist;
set<int> seen;
map<int, ii> coords;

void solve() {
    getInp([&](auto& in, int) {
        char c;
        ll from, to; in >> from;
        while(in >> c >> to) {
            adj[from].pb(to);
            adj[to].pb(from);
        }
    });

    int corner;
    for(auto [a, bs] : adj) {
        dist[a] = (int)1e8;

        if(SZ(bs) == 2) corner = a;
    }


    auto do_corner = [&](int v, int p1, int p2) {
        ii d = mp(coords[p1].fi != 0, coords[p1].se != 0);

        if(!d.fi || !d.se) {
            coords[v] = coords[p1] + d;
        }
        else {
            // last corner
            assert(coords.count(p2));
            coords[v] = mp( max(coords[p1].fi, coords[p2].fi),
                            max(coords[p1].se, coords[p2].se) );
        }
    };

    auto do_edge = [&](int v, int otherEdge) {
        assert(coords.count(otherEdge));

        auto [x, y] = coords[otherEdge];

        if(SZ(adj[otherEdge]) == 2) {
            // coming from corner
            if(!x) {
                coords[v] = mp(1, y);
            } else if(!y) {
                coords[v] = mp(x, 1);
            } else {
                assert(x == y);
                for(int u : adj[otherEdge]) {
                    if(!coords.count(u)) continue;

                    auto [x2, y2] = coords[otherEdge] - coords[u];
                    coords[v] = coords[otherEdge] - mp(y2, x2);
                    break;
                }
                assert(coords.count(v));
            }
        } else {
            assert(SZ(adj[otherEdge]) == 3);
            // coming from edge

            if(!y) {
                // bottom edge
                coords[v] = mp(x + 1, 0);
            } else if (!x) {
                // left edge
                coords[v] = mp(0, y + 1);
            } else if (x > y) {
                // right edge
                coords[v] = mp(x, y + 1);
            } else {
                assert(y > x);
                // top edge
                coords[v] = mp(x + 1, y);
            }
        }
    };

    coords[corner] = mp(0, 0);
    coords[adj[corner][0]] = mp(1, 0);
    coords[adj[corner][1]] = mp(0, 1);
    seen.insert(corner);
    seen.insert(adj[corner][0]);
    seen.insert(adj[corner][1]);

    queue<int> q;
    for(int u : adj[adj[corner][0]]) {
        if(!seen.insert(u).se) continue;
        q.push(u);
    }
    for (int u : adj[adj[corner][1]]) {
        if(!seen.insert(u).se) continue;
        q.push(u);
    }

    while(SZ(q)) {
        int v = q.front();
        q.pop();

        if(SZ(adj[v]) == 2) {
            // corner
            int p1 = adj[v][0],
                p2 = adj[v][1];

            if(coords.count(p1)) {
                do_corner(v, p1, p2);
            } else {
                assert(coords.count(p2));
                do_corner(v, p2, p1);
            }
        } else if(SZ(adj[v]) == 3) {
            // edge
            for (int p : adj[v]) {
                if(coords.count(p) && SZ(adj[p]) < 4) {
                    do_edge(v, p);
                    break;
                }
            }
        } else {
            assert(SZ(adj[v]) == 4);
            // inner done later
        }

        for(int u : adj[v]) {
            if(!seen.insert(u).se) continue;
            q.push(u);
        }
    }

    // Edge done. Now inner
    while(SZ(coords) < SZ(adj)) {
        for(auto [v, us] : adj) if(!coords.count(v)) {
            bool found = false;
            for (int u : us) if(coords.count(u)) {
                for (int u2 : us) if(coords.count(u2)) {
                    if(u == u2) continue;

                    for (int w : adj[u]) if(coords.count(w)) {
                        found |= (coords[w] + mp(1, 0) == coords[u] ||
                                  coords[w] + mp(0, 1) == coords[u])
                              && (coords[w] + mp(1, 0) == coords[u2] ||
                                  coords[w] + mp(0, 1) == coords[u2]);
                    }
                    if(found) {
                        coords[v] = mp( max(coords[u].fi, coords[u2].fi),
                                        max(coords[u].se, coords[u2].se));
                        found = false;
                        break;
                    }
                }
            }
        }
    }

    auto getCoord = [&](int i) {
        ii offsetTo1 = mp(47, 30) - coords[1];
        auto [x, y] = offsetTo1 + coords[i];
        return mp(x, 30 + 30 - y);
    };

    cout << pp(getCoord(2026), ",") << endl;
}

