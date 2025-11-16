#include <bits/stdc++.h>
using namespace std;

map<string, char> mp;
const int INF = 1e9;
vector<int> t;
int n;

void setup() {
    mp["1111110"] = '0'; mp["0110000"] = '1'; mp["1101101"] = '2';
    mp["1111001"] = '3'; mp["0110011"] = '4'; mp["1011011"] = '5';
    mp["1011111"] = '6'; mp["1110000"] = '7'; mp["1111111"] = '8';
    mp["1111011"] = '9';
}

string parse(vector<string>& a) {
    string s = "";
    int m = (a[0].size() + 1) / 4;
    for (int i = 0; i < m; i++) {
        string l1 = a[0].substr(i * 4, 3), l2 = a[1].substr(i * 4, 3), l3 = a[2].substr(i * 4, 3);
        string p = "";
        p += (l1[1] == '_' ? '1' : '0');
        p += (l2[2] == '|' ? '1' : '0');
        p += (l3[2] == '|' ? '1' : '0');
        p += (l3[1] == '_' ? '1' : '0');
        p += (l3[0] == '|' ? '1' : '0');
        p += (l2[0] == '|' ? '1' : '0');
        p += (l2[1] == '_' ? '1' : '0');
        s += mp[p];
    }
    return s;
}

long long toNum(string& s) {
    long long x = 0;
    for (char c : s) x = x * 10 + (c - '0');
    return x;
}

int val(char c, int i) {
    if (c == '8' || c == '7' || c == '4') return i;
    return INF;
}

void build(string& s, int v, int tl, int tr) {
    if (tl == tr) t[v] = val(s[tl], tl);
    else {
        int tm = (tl + tr) / 2;
        build(s, v * 2, tl, tm);
        build(s, v * 2 + 1, tm + 1, tr);
        t[v] = min(t[v * 2], t[v * 2 + 1]);
    }
}

void upd(int v, int tl, int tr, int pos, int val) {
    if (tl == tr) t[v] = val;
    else {
        int tm = (tl + tr) / 2;
        if (pos <= tm) upd(v * 2, tl, tm, pos, val);
        else upd(v * 2 + 1, tm + 1, tr, pos, val);
        t[v] = min(t[v * 2], t[v * 2 + 1]);
    }
}

int qry(int v, int tl, int tr, int l, int r) {
    if (l > r) return INF;
    if (l == tl && r == tr) return t[v];
    int tm = (tl + tr) / 2;
    return min(qry(v * 2, tl, tm, l, min(r, tm)),
               qry(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
}

bool findNextAnagram(string &s) {
    int n = s.size();
    if (n < 2) return false;
    int i = n - 2;
    while (i >= 0 && s[i] >= s[i + 1]) i--;
    if (i < 0) return false;
    int j = n - 1;
    while (s[j] <= s[i]) j--;
    swap(s[i], s[j]);
    reverse(s.begin() + i + 1, s.end());
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    setup();
    vector<string> a(3);
    getline(cin, a[0]);
    getline(cin, a[1]);
    getline(cin, a[2]);
    int k; cin >> k;

    string s = parse(a);
    long long org = toNum(s);
    string m = s;
    n = m.size();
    t.assign(4 * n, INF);
    build(m, 1, 0, n - 1);

    while (k--) {
        int idx = qry(1, 0, n - 1, 0, n - 1);
        if (idx == INF) break;
        char &c = m[idx];
        if (c == '8') c = '7';
        else if (c == '7') { c = '1'; upd(1, 0, n - 1, idx, INF); }
        else if (c == '4') { c = '0'; upd(1, 0, n - 1, idx, INF); }
    }

    string an = m;
    findNextAnagram(an);
    long long res = abs(org - toNum(an));
    cout << res << "\n";
}
