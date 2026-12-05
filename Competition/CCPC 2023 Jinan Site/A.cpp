#include <bits/stdc++.h>
using namespace std;

void solve()
{
  string s;
  cin >> s;
  int n = s.size();
  int h = 0;

  auto isSame = [&](int i, int j) -> bool
  {
    if ((s[i] == '(' || s[i] == ')') && (s[j] == '(' || s[j] == ')'))
      return true;
    if ((s[i] == '[' || s[i] == ']') && (s[j] == '[' || s[j] == ']'))
      return true;
    return false;
  };

  int cnt = 0, last = 0;
  for (int i = 0; i < n - 1;)
  {
    ++h;
    if (!isSame(i, i + 1))
    {
      ++i;
    }
    else
    {
      ++cnt;
      if (cnt > 2 || n - i - 1 < h)
      {
        cout << "No" << endl;
        return;
      }
      for (int l = i, r = i + 1; l >= i - h + 1 && r < n; --l, ++r)
      {
        if (!isSame(l, r))
        {
          cout << "No" << endl;
          return;
        }
      }
      i = last + 2 * h;
      if (isSame(i - 1, i))
      {
        cout << "No" << endl;
        return;
      }
      last = i;
      h = 0;
    }
  }

  cout << "Yes" << endl;
}

int main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}