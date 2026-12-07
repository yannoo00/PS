#include <iostream>
#include <algorithm>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;
typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n, m;
int arr[1001][1001];
int dir[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

queue<pipii> fire;
queue<pipii> q;


void FireBFS()
{
    int curLevel = fire.front().first;
    while (!fire.empty())
    {
        int r = fire.front().second.first;
        int c = fire.front().second.second;
        int depth = fire.front().first;

        if (depth != curLevel)
        {
            return;
        }

        fire.pop();

        for (int i = 0; i < 4; ++i)
        {
            int next_r = r + dir[i][0];
            int next_c = c + dir[i][1];

            if (next_r < 0 || next_r > n - 1 || next_c < 0 || next_c > m - 1) continue;
            if (!arr[next_r][next_c] || arr[next_r][next_c] == -1) continue;

            arr[next_r][next_c] = -1;
            fire.push({ depth + 1, {next_r, next_c} });
        }
    }
}



int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
        {
            if (s[j] == '#') continue;

            if (s[j] == '.') arr[i][j] = 1;

            else if (s[j] == 'J')
            {
                arr[i][j] = 2;
                q.push({ 0, {i, j} });
            }
            else if (s[j] == 'F')
            {
                arr[i][j] = -1;
                fire.push({ 0, {i, j} });
            }
        }
    }



    int prev_depth = 0;
    while (!q.empty())
    {
        int r = q.front().second.first;
        int c = q.front().second.second;
        int depth = q.front().first;
        q.pop();

        if (depth != prev_depth)
        {
            FireBFS();
        }

        prev_depth = depth;

        if (arr[r][c] == -1) continue;

        for (int i = 0; i < 4; ++i)
        {
            int next_r = r + dir[i][0];
            int next_c = c + dir[i][1];

            if (next_r < 0 || next_r > n - 1 || next_c < 0 || next_c > m - 1)
            {
                cout << depth + 1;
                return 0;
            }

            if (arr[next_r][next_c] == 1)
            {
                arr[next_r][next_c] = 2;

                q.push({ depth + 1, {next_r, next_c} });
            }
        }
    }

    cout << "IMPOSSIBLE";



    return 0;
}
