#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;

ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}

string op;
int n, p[2005];
vector<int> g[2005];

bool cmp(vector<int> &a, vector<int> &b)
{
  return a[1] < b[1];
}

void do_fi()
{
  if (n == 3)
  {
    if (p[1] == 3)
    {
      g[1][1] = 1, g[2][1] = 2, g[3][1] = 3;
      g[1][2] = 2, g[1][3] = 3;
      if (p[2] == 1)
      {
        g[2][2] = 1, g[2][3] = 3;
        g[3][2] = 2, g[3][3] = 1;
      }
      else
      {
        g[2][2] = 3, g[2][3] = 1;
        g[3][2] = 1, g[3][3] = 2;
      }
    }
    else
    {
      g[1][1] = p[1], g[1][2] = p[2], g[1][3] = p[3];
      int cnt = 1;
      while (++cnt <= 3)
      {
        next_permutation(p + 1, p + 4);
        for (int i = 1; i <= 3; i++)
          g[cnt][i] = p[i];
      }
    }
  }
  else
  {
    for (int i = 1; i <= n; i++)
      g[i][1] = i;
    for (int i = 1; i <= n; i++)
    {
      vector<int> tmp(1);
      for (int j = 1; j <= n; j++)
      {
        if (i == j)
          continue;
        tmp.push_back(j);
      }
      int k = p[i] - 1;
      if (!k)
      {
        for (int j = 2; j <= n; j++)
          g[i][j] = tmp[j - 1];
      }
      while (k--)
      {
        next_permutation(tmp.begin() + 1, tmp.end());
      }
      for (int j = 2; j <= n; j++)
        g[i][j] = tmp[j - 1];
    }
  }
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= n; j++)
      cout << g[i][j] << ' ';
    cout << endl;
  }
}

void do_se()
{
  if (n == 3)
  {
    sort(g + 1, g + n + 1);
    if (g[1][1] == 1 && g[2][1] == 2 && g[3][1] == 3)
    {
      p[1] = 3;
      for (int i = 2; i <= 3; i++)
      {
        p[i] = 1;
        while (prev_permutation(g[i].begin() + 2, g[i].begin() + 4))
          p[i]++;
      }
    }
    else
    {
      for (int i = 1; i <= n; i++)
        p[i] = g[1][i];
    }
  }
  else
  {
    sort(g + 1, g + n + 1, cmp);
    for (int i = 1; i <= n; i++)
    {
      p[i] = 1;
      while (prev_permutation(g[i].begin() + 2, g[i].begin() + n + 1))
        p[i]++;
    }
  }
  for (int i = 1; i <= n; i++)
    cout << p[i] << ' ';
  cout << endl;
}

void solve()
{
  cin >> op >> n;
  for (int i = 1; i <= n; i++)
    g[i].resize(n + 5);
  if (op == "first")
  {
    for (int i = 1; i <= n; i++)
      cin >> p[i];
    do_fi();
  }
  else
  {
    for (int i = 1; i <= n; i++)
    {
      for (int j = 1; j <= n; j++)
        cin >> g[i][j];
    }
    do_se();
  }
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}