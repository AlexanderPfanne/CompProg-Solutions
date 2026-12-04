#include "../utils.cc"

int compute(string& s) {
    // i = length of sequence
    FOR(i, 1, SZ(s)) {
        bool ok =  true;
        
        // j = position in sequence
        FOR(j, 0, i) {
            char c = '?';

            for(int k = j; k < SZ(s); k += i) {
                if (s[k] == '?') continue;

                if (c == '?') c = s[k];
                else if(c != s[k]) ok = false;
            }
            if(!ok) break;

        }
        if(ok) return i;
    }
    return SZ(s);
}

void solve() {
    ll res = 0;
    vector<string> ss = getInp([&](auto& in, int) {
        string s; in >> s;
        res += compute(s);
    });

    cout << res << endl;
}

