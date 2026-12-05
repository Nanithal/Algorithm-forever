#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

void solve()
{
  int n;
  cin >> n;
  vector<int> d(n + 1);
  for (int i = 1; i <= n - 1; ++i)
  {
    int u, v;
    cin >> u >> v;
    ++d[u];
    ++d[v];
  }

  if (n == 2)
  {
    cout << "Bob" << endl;
    return;
  }

  int l = 0;
  for (int i = 1; i <= n; ++i)
  {
    if (d[i] == 1)
    {
      ++l;
    }
  }

  if ((n - 1 - l) % 2 == 0)
  {
    cout << "Bob" << endl;
  }
  else
  {
    cout << "Alice" << endl;
  }
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  int _ = 1;
  // cin >> _;
  while (_--)
    solve();

  return 0;
}
