#include "../utils.cc"

#undef endl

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

string doOpCap(string& s, string& op) {
    string newS = doOp(s, op);
    while(SZ(newS) > 1 && newS[0] == '0') newS = newS.substr(1);
    return SZ(newS) > 4 ? s : newS;
}

set<ll> vals;
vector<string> ss;

void go(string val = "0") {
    if(!vals.insert(stoll(val)).se) return;
    for (string& op : ss) go(doOpCap(val, op)); 
}


void solve() {
    string s;
    while(cin >> s) {
        s = s.substr(1);
        s.pop_back();
        ss.pb(s);
    }

    go();

    cout << accumulate(ALL(vals), 0l) << endl;
}

