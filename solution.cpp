#include <algorithm>
#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 3, maxm = 6e5 + 3;
int n, m;
int u[maxm], v[maxm], fst[maxn], nxt[maxm], uu[maxm], vv[maxm];
int dfn[maxn], low[maxn], num, root, cnt, id, col[maxn];
bool book[maxn];
bool state[maxn]; // 0 初值，1 存在奇环
int stk[maxn], top;
vector<int> dcc[maxn];

void tarjan(int x, int in_edge) {
    dfn[x] = low[x] = ++num;
    stk[++top] = x;
    // if (x == root && fst[x] == 0) {
    //     // 孤立点
    //     dcc[++cnt].push_back(x);
    //     return;
    // }
    for (int i = fst[x]; i; i = nxt[i]) {
        if (i == in_edge + m || i == in_edge - m) continue;
        int y = v[i];
        if (!dfn[y]) {
            tarjan(y, i);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x]) {
                ++cnt;
                dcc[cnt].push_back(x);
                int z;
                do {
                    z = stk[top--];
                    dcc[cnt].push_back(z);
                } while (z != y);
                
            }
        }
        else {
            low[x] = min(low[x], dfn[y]);
        }
    }
}

void addedge(int p, int q) {
    ++id;
    uu[id] = p, vv[id] = q;
    nxt[id] = fst[p], fst[p] = id;
}
bool is_bipar;
void dfs(int cur, int x, int color) {
    // if (cur == 3) {
    //     cout << "fuck" << endl;
    //     for (int i = 1; i <= n; ++i)
    //         cout << col[i] << " ";
    //     cout << endl;
    // }
    book[x] = true;
    col[x] = color;
    for (int i = fst[x]; i; i = nxt[i]) {
        int y = v[i];
        vector<int>::iterator it = lower_bound(dcc[cur].begin(), dcc[cur].end(), y);
        if (it == dcc[cur].end()) continue;
        if ((*it) != y) continue;
        // for (int i = 1; i <= n; ++i)
        //     cout << col[i] << " ";
        // cout << endl;
        if (!book[y]) {
            // cout << "dfs" << cur << " " << y << endl;
            dfs(cur, y, 3 - color);
        } else if (col[y] == color) {
            // 不是二分图
            is_bipar = false;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> u[i] >> v[i];
        nxt[i] = fst[u[i]], fst[u[i]] = i;
        int j = i + m;
        u[j] = v[i], v[j] = u[i];
        nxt[j] = fst[u[j]], fst[u[j]] = j;
    }
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) {
            root = i;
            tarjan(i, 4 * m);
            top = 0;
        }
    }
    // memset(fst, 0, sizeof(fst));
    // memset(nxt, 0, sizeof(nxt));
    for (int i = 1; i <= cnt; ++i)
        sort(dcc[i].begin(), dcc[i].end());
    // for (int i = 1; i <= cnt; ++i) {
    //     for (unsigned j = 0; j < dcc[i].size(); ++j)
    //         cout << dcc[i][j] << " ";
    //     cout << endl;
    // }
    for (int i = 1; i <= cnt; ++i) {
        int x = dcc[i][0];
        is_bipar = true;
        dfs(i, x, 1);
        for (unsigned j = 0; j < dcc[i].size(); ++j) {
            int cur = dcc[i][j];
            col[cur] = 0;
            book[cur] = false;
        }
        if (dcc[i].size() == 2) {
            continue;
        }
        if (!is_bipar) {
            for (unsigned j = 0; j < dcc[i].size(); ++j) {
                // cout << dcc[i][j] << endl;
                state[dcc[i][j]] = true;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (!state[i])
            ++ans;
    for (int i = 1; i <= cnt; ++i) dcc[i].clear();
    return cout << ans << endl, 0;
}