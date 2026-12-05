#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

void solve()
{
  int n;
  cin >> n;
  int m = 1000;
  vector<vector<int>> mat(m + 1, vector<int>(m + 1, 0));

  auto count = [&](int l, int r) -> int
  {
    return (l >= 0 && r >= 4) + (l >= 1 && r >= 3) + (l >= 2 && r >= 2) +
           (l >= 3 && r >= 1) + (l >= 4 && r >= 0);
  };

  auto check = [&](int x, int y, int op) -> int
  {
    int res = 0;
    int cnt1 = 0, cnt2 = 0;

    for (int i = 0; i <= 4; ++i)
    {
      int nx = x - i;
      if (nx <= 0 || mat[nx][y] != op)
        break;
      ++cnt1;
    }
    for (int i = 0; i <= 4; ++i)
    {
      int nx = x + i;
      if (nx > m || mat[nx][y] != op)
        break;
      ++cnt2;
    }
    res += count(cnt1 - 1, cnt2 - 1);

    cnt1 = 0, cnt2 = 0;
    for (int i = 0; i <= 4; ++i)
    {
      int ny = y - i;
      if (ny <= 0 || mat[x][ny] != op)
        break;
      ++cnt1;
    }
    for (int i = 0; i <= 4; ++i)
    {
      int ny = y + i;
      if (ny > m || mat[x][ny] != op)
        break;
      ++cnt2;
    }
    res += count(cnt1 - 1, cnt2 - 1);

    cnt1 = 0, cnt2 = 0;
    for (int i = 0; i <= 4; ++i)
    {
      int nx = x - i, ny = y - i;
      if (nx <= 0 || ny <= 0 || mat[nx][ny] != op)
        break;
      ++cnt1;
    }
    for (int i = 0; i <= 4; ++i)
    {
      int nx = x + i, ny = y + i;
      if (nx > m || ny > m || mat[nx][ny] != op)
        break;
      ++cnt2;
    }
    res += count(cnt1 - 1, cnt2 - 1);

    cnt1 = 0, cnt2 = 0;
    for (int i = 0; i <= 4; ++i)
    {
      int nx = x - i, ny = y + i;
      if (nx <= 0 || ny > m || mat[nx][ny] != op)
        break;
      ++cnt1;
    }
    for (int i = 0; i <= 4; ++i)
    {
      int nx = x + i, ny = y - i;
      if (nx > m || ny <= 0 || mat[nx][ny] != op)
        break;
      ++cnt2;
    }
    res += count(cnt1 - 1, cnt2 - 1);

    return res;
  };

  int cnt1 = 0, cnt2 = 0;
  for (int i = 1; i <= n; ++i)
  {
    int x, y;
    cin >> x >> y;
    if (i & 1)
    {
      mat[x][y] = 1;
      cnt1 += check(x, y, 1);
      cout << cnt1 << ' ';
    }
    else
    {
      mat[x][y] = 2;
      cnt2 += check(x, y, 2);
      cout << cnt2 << ' ';
    }
  }
  cout << endl;
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  int _ = 1;
  cin >> _;
  while (_--)
    solve();

  return 0;
}
