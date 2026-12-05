#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, m, b[15];

void get(int len)
{
  vector<int> a(len + 5);
  for (int i = 1; i <= len; i++)
    cin >> a[i];
  vector<vector<int>> pos(m + 5);
  vector<int> idx(m + 5);
  for (int i = 1; i <= len; i++)
  {
    pos[a[i]].push_back(i);
  }
  int res = 0;
  for (idx[1] = 0; idx[1] < pos[b[1]].size(); idx[1]++)
  {
    bool ok = true;
    for (int j = 2; j <= m; j++)
    {
      while (idx[j] < pos[b[j]].size() &&
             pos[b[j]][idx[j]] < pos[b[j - 1]][idx[j - 1]])
        idx[j]++;
      if (idx[j] == pos[b[j]].size())
      {
        ok = false;
        break;
      }
    }
    for (int j = 2; j <= m; j++)
      idx[j]++;
    if (ok)
      res++;
    else
      break;
  }
  cout << res << endl;
}

void solve()
{
  cin >> m;
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  cin >> n;
  while (n--)
  {
    int len;
    cin >> len;
    get(len);
  }
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}