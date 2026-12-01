
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

void solve()
{
  int n, m;
  cin >> n >> m;
  vector<vector<int>> sa(n + 1);
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;
    sa[u].push_back(v);
    sa[v].push_back(u);
  }
  for (int i = 1; i <= n; i++)
  {
    sort(sa[i].begin(), sa[i].end());
    cout << sa[i].size() << ' ';
    for (auto p : sa[i])
      cout << p << ' ';
    cout << endl;
  }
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
