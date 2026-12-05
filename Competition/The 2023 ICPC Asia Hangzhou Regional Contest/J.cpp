#include <bits/stdc++.h>
using namespace std;

bool ask(int u, int v)
{
  cout << "? " << u << ' ' << v << endl;
  bool connect;
  cin >> connect;
  return connect;
}

void solve()
{
  int n;
  cin >> n;
  int cnt = 0;
  int a = 0, b = 0;
  for (int u = 1; u <= n; u += 2)
  {
    int v = u + 1;
    if (v > n)
      break;
    bool connect = ask(u, v);
    if (connect)
    {
      ++cnt;
      a = u;
      b = v;
    }
  }

  if (cnt >= 2)
  {
    cout << "! 1" << endl;
    return;
  }
  if ((n & 1) == 0 && (cnt == 0))
  {
    cout << "! 1" << endl;
    return;
  }

  vector<int> rem;
  for (int i = 1; i <= n; ++i)
  {
    if (i != a && i != b)
    {
      rem.push_back(i);
    }
    if (rem.size() >= 3)
      break;
  }

  if ((n & 1) && cnt == 0)
  {
    int u = n;
    if (ask(u, rem[0]) && ask(u, rem[1]) && ask(u, rem[2]))
    {
      cout << "! 2" << endl;
    }
    else
    {
      cout << "! 1" << endl;
    }
    return;
  }

  if (ask(a, rem[0]))
  {
    if (ask(a, rem[1]))
    {
      cout << "! 2" << endl;
    }
    else
    {
      cout << "! 1" << endl;
    }
  }
  else
  {
    if (ask(b, rem[0]))
    {
      if (ask(b, rem[1]))
      {
        cout << "! 2" << endl;
      }
      else
      {
        cout << "! 1" << endl;
      }
    }
    else
    {
      cout << "! 1" << endl;
    }
  }
}

int main()
{
  int t;
  cin >> t;
  while (t--)
    solve();

  return 0;
}