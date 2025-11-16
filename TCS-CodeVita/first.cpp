/*      
────────────────────────────
░░░░░░░░░░░░░░░░░░░░░░░░
Dad is watching over--->
░░░░░░░░░░░░░░░░░░░░░░░░
────────────────────────────
Prahlad_07     
*/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define F first
#define S second
#define vi vector<int>
#define pii pair<int,int>
#define vpi vector<pii>
#define pb push_back
#define rep(i, n) for (int i = 0; i < (n); i++)
#define all(x) (x).begin(), (x).end()
#define endl "\n"

int n, m;
vector<vector<char>> grid;
int ladderSize;
pii startPos, targetPos;
int startOrientation, targetOrientation;

bool isValid(int r, int c, int orientation) {
    if (orientation == 0) {
        if (r < 0 || r >= n || c < 0 || c + ladderSize > m) return false;
        for (int k = 0; k < ladderSize; k++) {
            if (grid[r][c + k] == 'B') return false;
        }
    } else {
        if (r < 0 || r + ladderSize > n || c < 0 || c >= m) return false;
        for (int k = 0; k < ladderSize; k++) {
            if (grid[r + k][c] == 'B') return false;
        }
    }
    return true;
}

int ladderSolver() {
    struct State {
        int r, c, orientation, dist;
    };

    queue<State> q;
    q.push({startPos.F, startPos.S, startOrientation, 0});
    set<pair<pii, int>> visited;
    visited.insert({{startPos.F, startPos.S}, startOrientation});

    while (!q.empty()) {
        State cur = q.front();
        q.pop();

        if (cur.r == targetPos.F && cur.c == targetPos.S && cur.orientation == targetOrientation)
            return cur.dist;

        int dr[] = {0, 0, 1, -1};
        int dc[] = {1, -1, 0, 0};

        rep(i, 4) {
            int nr = cur.r + dr[i];
            int nc = cur.c + dc[i];
            if (isValid(nr, nc, cur.orientation)) {
                if (visited.find({{nr, nc}, cur.orientation}) == visited.end()) {
                    visited.insert({{nr, nc}, cur.orientation});
                    q.push({nr, nc, cur.orientation, cur.dist + 1});
                }
            }
        }

        int newOrientation = 1 - cur.orientation;
        if (isValid(cur.r, cur.c, newOrientation)) {
            if (visited.find({{cur.r, cur.c}, newOrientation}) == visited.end()) {
                visited.insert({{cur.r, cur.c}, newOrientation});
                q.push({cur.r, cur.c, newOrientation, cur.dist + 1});
            }
        }
    }
    return -1;
}

void rusherFunction(int tt) {
    cin >> n >> m;
    grid.assign(n, vector<char>(m));

    vpi sourceCells, targetCells;

    rep(i, n) {
        rep(j, m) {
            cin >> grid[i][j];
            if (grid[i][j] == 'l') sourceCells.pb({i, j});
            if (grid[i][j] == 'L') targetCells.pb({i, j});
        }
    }

    if (sourceCells.empty() || targetCells.empty()) {
        cout << "Impossible" << endl;
        return;
    }

    ladderSize = sourceCells.size();
    if (ladderSize != (int)targetCells.size() || ladderSize == 0) {
        cout << "Impossible" << endl;
        return;
    }

    startPos = sourceCells[0];
    startOrientation = 0;
    if (ladderSize > 1 && sourceCells[1].F != sourceCells[0].F)
        startOrientation = 1;

    targetPos = targetCells[0];
    targetOrientation = 0;
    if (ladderSize > 1 && targetCells[1].F != targetCells[0].F)
        targetOrientation = 1;

    int ans = ladderSolver();
    if (ans == -1) cout << "Impossible" << endl;
    else cout << ans << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int tt = 1;
    cin >> tt;
    while (tt--) {
        rusherFunction(tt);
    }
    return 0;
}
