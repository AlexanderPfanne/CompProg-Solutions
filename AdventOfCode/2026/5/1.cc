#include "../utils.cc"

string doOp(string s, string op) {
    if (op[0] == '*') {
        ll v = stoll(s);
        return to_string(v * (ll)(op[1] - '0'));
    }
    if (op[0] == '/') {
        ll v = stoll(s);
        return to_string(v / (ll)(op[1] - '0'));
    }
    if (op == "oct") {
        ll v = stoll(s);

        stringstream str;
        str << oct << v;
        return str.str();
    }

    if (op == "bksp") {
        s.pop_back();
        if(s == "") s = "0";
        return s;
    }

    if (op[1] == '-' && op[2] == '>') {
        char from = op[0];
        char to = op[3];

        F0R(i, SZ(s)) if(s[i] == from) s[i] = to;
        return s;
    }

    return s + op;
}

set<ll> vals;
vector<string> ss;

void go(int i = 0, string val = "0", int iter = 0) {
    vals.insert(stoll(val));
    if(iter == 3) return;

    string newVal = doOp(val, ss[i]);
    F0R(j, 4) go(j, newVal, iter + 1);
}


void solve() {
    string s;
    while(cin >> s) {
        s = s.substr(1);
        s.pop_back();
        ss.pb(s);
    }


    sort(ALL(ss));
    do {
        go();
    } while(next_permutation(ALL(ss)));

    cout << accumulate(ALL(vals), 0) << endl;
}

