#include "../utils.cc"

int R, C;
vector<string> ss;

bool ok(int r, int c) {
    return r >= 0 && c >= 0 && r < R && c < C
        && ss[r][c] == '#';
}

void solve() {
    ll res = 0;

    ss = getInp();
    R = SZ(ss);
    C = SZ(ss[0]);

    F0R(r, R) F0R(c, C) {
        FOR(d, 1, min(R - r, C - c)) {
            res += ok(r, c) && ok(r + d, c) && ok(r, c + d) && ok(r + d, c + d);
        }
        FOR(dr, 1, R) FOR(dc, 1, C) {
            res += ok(r, c)
                && ok(r + dr, c + dc)
                && ok(r + dc, c - dr)
                && ok(r + dr + dc, c + dc - dr);
        }
    }

    cout << res << endl;
}

