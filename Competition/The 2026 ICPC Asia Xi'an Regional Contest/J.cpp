#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int inf = 5e18, N = 4e5 + 5;
int min(int a, int b)
{
  return a < b ? a : b;
}
int max(int a, int b)
{
  return a > b ? a : b;
}

int n, p[N], idx = 0;
string ans;

int find(int x)
{
  if (x != p[x])
    p[x] = find(p[x]);
  return p[x];
}

void solve()
{
  cin >> n;
  ans.resize(2 * n + 5);
  for (int i = 1; i <= 2 * n; i++)
    p[i] = i;
  vector<int> a(2 * n + 5), vis(2 * n + 5), lst(n + 5);
  for (int i = 1; i <= 2 * n; i++)
  {
    cin >> a[i];
    if (lst[a[i]])
    {
      int u = i, v = lst[a[i]];
      int pu = find(u), pv = find(v);
      p[pu] = pv;
    }
    else
      lst[a[i]] = i;
  }
  for (int i = 1; i <= 2 * n; i++)
  {
    if (i + 1 == 2 * n)
    {
      ans[i] = '(', ans[2 * n] = ')';
      break;
    }
    int j = i + 1, pi = find(i), pj = find(j);
    if (pi != pj)
    {
      p[pi] = pj;
      ans[i] = '(', ans[j] = ')';
      i = j;
      continue;
    }
    while (j <= 2 * n)
    {
      if (j == 2 * n)
      {
        ans[i] = '(', ans[j] = ')', i = j;
        break;
      }
      int px = find(j), py = find(j + 1);
      if (px != py)
        p[px] = py, ans[j] = '(', ans[j + 1] = ')', j += 2;
      else
      {
        pi = find(i);
        p[pi] = px;
        ans[i] = '(', ans[j] = ')';
        i = j;
        break;
      }
    }
    i = j;
  }
  for (int i = 1; i <= 2 * n; i++)
    cout << ans[i];
  cout << endl;
}

signed main()
{
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}
