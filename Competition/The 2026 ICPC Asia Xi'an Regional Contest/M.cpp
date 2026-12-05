#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
int min(int a, int b)
{
  return a < b ? a : b;
}
int max(int a, int b)
{
  return a > b ? a : b;
}

void solve()
{
  cin >> n;
  vector<string> s(5);
  vector<int> cnt(5), ans(5, 2000), flag(5);
  for (int i = 1; i <= 4; i++)
    cin >> s[i], s[i] = ' ' + s[i];
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= 4; j++)
    {
      if (s[j][i] == 'H')
      {
        cnt[j]++;
        if (cnt[j] == 100)
        {
          cnt[j] = 0;
          for (int k = 1; k <= 4; k++)
          {
            if (k == j)
              continue;
            ans[k] += 30;
          }
        }
      }
      else if (s[j][i] == 'J')
        ans[j] -= 50, cnt[j] = 0;
      else if (s[j][i] == 'A')
        ans[j] -= 100, cnt[j] = 0;
      else if (s[j][i] == 'M')
        ans[j] -= 200, cnt[j] = 0;
      else if (s[j][i] == 'C')
        cnt[j] = 0;
    }
    for (int j = 1; j <= 4; j++)
    {
      ans[j] = min(ans[j], 2000);
      if (ans[j] <= 0)
        flag[j] = 1;
    }
  }
  for (int i = 1; i <= 4; i++)
  {
    if (flag[i])
      cout << 0 << ' ';
    else
      cout << ans[i] << ' ';
  }
  cout << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}
/*
1
103
MMMMMMMMMMCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
CJCJCJCJHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHJJJCJCJCJCJCJCJCJCJCJCJCJCJCJCJCJCJCJC
HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHAHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
*/