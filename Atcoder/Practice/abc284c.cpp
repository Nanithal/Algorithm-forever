
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

vector<vector<int>> sa(101);
bool visited[101];

void dfs(int p)
{
  visited[p] = true;
  for (auto q : sa[p])
  {
    if(!visited[q])
    dfs(q);
  }
}

// 非递归版本
void dfs1(int s) {
    stack<int> st;

    st.push(s);
    visited[s] = true;

    while (!st.empty()) {
        int u = st.top();
        st.pop();

        for (int v : sa[u]) {
            if (!visited[v]) {
                visited[v] = true;
                st.push(v);
            }
        }
    }
}

void solve()
{
  int n, m, ans = 0;
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;
    sa[u].push_back(v);
    sa[v].push_back(u);
  }
  for (int i = 1; i <= n; i++)
  {
    if (!visited[i])
    {
      ans++;
      dfs(i);
    }
  }
  cout << ans << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  // cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
