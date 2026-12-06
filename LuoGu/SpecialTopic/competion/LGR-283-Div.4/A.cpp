// https://www.luogu.com.cn/problem/B4521

#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int m = 60 * 1000 / n;
    cout << m << ' ' << m << ' ' << m / 2 << ' ' << m / 2 << ' ' << m << '\n';
    return 0;
}