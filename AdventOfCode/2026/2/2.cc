#include "../utils.cc"

vector<char> o = {'r', 'o', 'y', 'g', 'b', 'v'};
map<char, int> cnt;

void solve() {
    ll res = 0;

    string s; cin >> s;
    for(char c : s) cnt[c]++;

    int lastP = 0;
    F0R(i, SZ(o)) {
        int p = (-i + SZ(o)) % SZ(o);
        if(!cnt[o[p]]) continue;

        if(lastP == p) res += SZ(o) * cnt[o[p]];
        else res += SZ(o) * (cnt[o[p]] - 1) + (p - lastP + SZ(o)) % SZ(o);

        lastP = p;
    }

    /*
    res += SZ(o) * cnt['r'];
    res += SZ(o) * (cnt['o'] - 1);
    res += SZ(o) * (cnt['v'] - 1);
    res += SZ(o) * (cnt['b'] - 1);
    res += SZ(o) * (cnt['y'] - 1);

    res += 5;
    res += 5;
    res += 4;
    res += 5;
    */

    cout << res << endl;
}

