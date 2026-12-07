#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;

int n, m, complete;
int pre[16];
int dp[100000][16]; //2^16 < 100,000
int edges[16][16];

const int INF = 987654321;
int ans = INF;


// cur까지 state들을 방문해서 cost를 쓰고 왔다.
void Recursion(int state, int cur, int cost)
{
    if (dp[state][cur] < cost)
    {
        return;
    }
    //모든 곳을 방문하고 목적지로 돌아왔다면
    if ((state == complete))
    {
        int w = edges[cur][n + 1];
        // 돌아갈 길이 없는 경우 
        if (w == INF)
            return;
        //돌아갈 길이 있고, 최소 거리라면 갱신
        ans = min(ans, w + cost);

        return;
    }

    dp[state][cur] = cost;

    //나와 연결된 모든 곳을 방문(prev로 방문 가능여부 검사)
    for (int i = 1; i <= n + 1; ++i)
    {
        if (edges[cur][i] == INF) continue;

        int w = edges[cur][i];
        int next_2bit = 1 << i;

        //먼저 가야 하는 동네를 아직 가지 않았음
        if ((pre[i] != i) && !((1 << pre[i]) & state))
        {
            continue;
        }
        //이전 탐색에서 이미 방문한 동네임 
        if (next_2bit & state)
        {
            continue;
        }

        Recursion(state + next_2bit, i, cost + w);
    }
}



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);



    /* 초기화~~ */
    for (int i = 1; i <= 15; ++i) pre[i] = i;

    for (int i = 0; i < 100000; ++i)
    {
        for (int j = 1; j <= 15; ++j)
        {
            dp[i][j] = INF;
        }
    }

    for (int i = 1; i <= 15; ++i)
    {
        for (int j = 1; j <= 15; ++j)
        {
            edges[i][j] = INF;
        }
    }
    /* ~~초기화 */



    cin >> n >> m;
    complete = pow(2, n + 1) - 2;
    for (int i = 1; i <= n; ++i)
    {
        cin >> pre[i];
    }

    int u, v, w;
    for (int i = 0; i < m; ++i)
    {
        cin >> u >> v >> w;
        edges[u][v] = min(edges[u][v], w);
    }

    for (int i = 1; i <= n; ++i)
    {
        if (edges[n + 1][i] == INF) continue;
        if (pre[i] != i) continue;

        Recursion((1 << i), i, edges[n + 1][i]);
    }


    if (ans != INF)
    {
        cout << ans;
    }
    else
    {
        cout << -1;
    }

    return 0;
}
