#include "../utils.cc"

void solve() {
    ll res = 0;
    vector<string> ss = getInp();

    int R = SZ(ss), C = SZ(ss[0]);

    F0R(r, R) F0R(c, C) FOR(d, 1, min(R - r, C - c)) {
        res += ss[r][c] == '#' && ss[r + d][c] == '#' && ss[r][c + d] == '#' && ss[r + d][c + d] == '#';
    }

    cout << res << endl;
}

