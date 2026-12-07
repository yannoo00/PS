#include <iostream>
#include <algorithm>
#include <string.h>
#include <vector>

using namespace std;

int arr[101][101];
bool visit[101][101];
int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
int n, m, last;
vector<pair<int, int>> cand;

void Recursion(int r, int c)
{
    if(visit[r][c]) return;

    visit[r][c] = true;

    if(arr[r][c])
    {
        cand.push_back({r, c});
        last--;
        return;
    }

    for(int i=0; i<4; ++i)
    {
        int next_r = r+dir[i][0];
        int next_c = c+dir[i][1];
        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m) continue;

        Recursion(next_r, next_c);
    }
}



int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            cin >> arr[i][j];
            last += arr[i][j];
        }
    }

    int turn{0};
    while(last > 0)
    {
        turn++;
        int old_last = last;
        memset(visit, 0, sizeof(visit));

        Recursion(0, 0);

        if(!last)
        {
            cout << turn << endl;
            cout << old_last;
            break;
        }
        
        for(auto &iter : cand)
        {
            arr[iter.first][iter.second] = 0;
        }
        cand.clear();
    }

    return 0;
}
