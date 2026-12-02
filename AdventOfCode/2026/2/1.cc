#include "../utils.cc"

vector<char> o = {'r', 'o', 'y', 'g', 'b', 'v'};

void solve() {
    ll res = 0;
    char pos = 0;

    string s; cin >> s;
    for(char c : s) {
        do {
            pos = (pos + 1) % SZ(o);
            res++;
        } while (o[pos] != c);
    }

    cout << res << endl;
}

