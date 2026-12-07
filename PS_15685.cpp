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
typedef pair<int, int> pii;

int n, m;
int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
int arr[101][101];

vector<int> moved;

/*
끝 점 좌표, 끝 점이 선택받은 방향, 최종 세대, 현재 세대
*/
void CreateDragonCurve(int r, int c, int d, int g, int cur_g)
{
    if(g == cur_g)
        return;
    
    //끝 점 기준 90도 회전
    int len = moved.size();
    int next_r = r;
    int next_c = c;
    for(int i=len-1; i>=0; --i)
    {
        int new_d = (moved[i]-1);
        if(new_d<0) new_d = 3;
        
        next_r += dir[new_d][0];
        next_c += dir[new_d][1];
        arr[next_r][next_c] = 1;

        moved.push_back(new_d);
    }
    
    CreateDragonCurve(next_r, next_c, d, g, cur_g+1);
}


int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    int r, c, d, g;
    for(int i=0; i<n; ++i)
    {
        cin >> c >> r >> d >> g;
        moved.clear();
        if(d == 1) d=3;
        else if (d==3) d=1;

        arr[r][c] = 1;
        arr[r+dir[d][0]][c+dir[d][1]] = 1;

        moved.push_back(d);
        CreateDragonCurve(r+dir[d][0], c+dir[d][1], d, g, 0);
    }

    int ans{0};
    for(int i=0; i<100; ++i)
    {
        for(int j=0; j<100; ++j)
        {
            if(arr[i][j] && arr[i+1][j] && arr[i][j+1] && arr[i+1][j+1])
            {
                ans++;
            }
        }
    }
    cout << ans;

    return 0;
}
