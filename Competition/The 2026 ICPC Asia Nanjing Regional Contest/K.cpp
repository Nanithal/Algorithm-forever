#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;

void solve()
{
  int n;
  cin >> n;
  string s;
  cin >> s;
  vector<int> score(n + 1);
  int sz = s.size();

  vector<int> rds(11, 0);
  int round = 1, cnt = 0, p = 1;

  auto getExtra = [&](int i, int type) -> int
  {
    int res = 0;
    if (i + 1 < sz)
    {
      if (s[i + 1] == 'X')
      {
        res += 10;
      }
      else
      {
        res += s[i + 1] - '0';
      }
    }
    if (type == 0)
    {
      if (i + 2 < sz)
      {
        if (s[i + 2] == 'X')
        {
          res += 10;
        }
        else if (s[i + 2] == '/')
        {
          res = 10;
        }
        else
        {
          res += s[i + 2] - '0';
        }
      }
    }
    return res;
  };

  auto getScore = [&](int i)
  {
    if (s[i] == 'X')
    {
      return 10;
    }
    else if (s[i] == '/')
    {
      return 10 - (s[i - 1] - '0');
    }
    return s[i] - '0';
  };

  for (int i = 0; i < sz; ++i)
  {
    if (round == 10)
    {
      if (s[i] == 'X')
      {
        rds[round] = getScore(i) + getScore(i + 1) + getScore(i + 2);
        i += 2;
      }
      else if (i + 1 < sz && s[i + 1] == '/')
      {
        rds[round] = getScore(i) + getScore(i + 1) + getScore(i + 2);
        i += 2;
      }
      else
      {
        rds[round] = getScore(i) + getScore(i + 1);
        ++i;
      }
      for (int r = 1; r <= round; ++r)
      {
        score[p] += rds[r];
      }
      fill(rds.begin(), rds.end(), 0);
      ++p;
      round = 1;
      continue;
    }
    if (s[i] == 'X')
    {
      cnt = 0;
      rds[round++] = 10 + getExtra(i, 0);
    }
    else if (s[i] == '/')
    {
      cnt = 0;
      rds[round++] = 10 + getExtra(i, 1);
    }
    else
    {
      ++cnt;
      rds[round] += getScore(i);
      if (cnt >= 2)
      {
        ++round;
        cnt = 0;
      }
    }
  }

  for (int i = 1; i <= n; ++i)
  {
    cout << score[i] << ' ';
  }
  cout << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);

  int _ = 1;
  cin >> _;
  while (_--)
    solve();

  return 0;
}