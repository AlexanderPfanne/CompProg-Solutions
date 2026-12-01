#include "../utils.cc"

void solve() {
    map<ll, int> cnt;
    getInp([&](auto& in, int) {
            int x; in >> x;
            cnt[x]++;
    });

    vector<pair<int, ll>> l;
    for(auto& [a, b] : cnt) l.eb(b, a);
    sort(RALL(l));

    cout << l[0] * l[1] * l[2] << endl;
}

