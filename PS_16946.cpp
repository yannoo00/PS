#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>
#include <unordered_map>


using namespace std;

int n, m, cnt, val;
int arr [1000][1000]; 
int visit [1000][1000];
int dp [1000][1000]; // <value, cnt>

int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // 상, 하, 좌, 우

unordered_map<int, int> used;



int GetSum(int r, int c)
{
    int ret = 0;

    for(int i=0; i<4; ++i) //상하좌우에 대해서
    {
        int next_r = r + dir[i][0];
        int next_c = c + dir[i][1];
        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m || arr[next_r][next_c]) continue; //벽이거나 범위 밖이면 continue

        int distinct = visit[next_r][next_c]; //cnt넘버를 식별자로 활용

        if(used[distinct] == cnt) continue;
        
        used[distinct] = cnt;
        ret += dp[next_r][next_c];
    }

    return ret%10;
}


void CountingDFS(int r, int c)
{
    val = (val+1)%10;
    visit[r][c] = cnt;

    for(int i=0; i<4; ++i)
    {
        int next_r = r + dir[i][0];
        int next_c = c + dir[i][1];
        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m || arr[next_r][next_c]) continue; //벽이거나 범위 밖이면 continue
        if(visit[next_r][next_c] == cnt) continue;

        CountingDFS(next_r, next_c);
    }
}


void SetDFS(int r, int c)
{
    dp[r][c] = val;
    visit[r][c] = cnt;

    for(int i=0; i<4; ++i)
    {
        int next_r = r+dir[i][0];
        int next_c = c+dir[i][1];
        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m || arr[next_r][next_c]) continue; //벽이거나 범위 밖이면 continue
        if(visit[next_r][next_c] == cnt) continue;

        SetDFS(next_r, next_c);
    }
}




int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    cin >> n >> m;
    cin.ignore();

    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            visit[i][j] = 1987654321;
        }
    }


    for(int i=0; i<n; ++i)
    {
        string s;
        getline(cin, s);

        for(int j=0; j<m; ++j)
        {
            arr[i][j] = s[j]-'0';
        }
    }



    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            if(!arr[i][j] && (visit[i][j] > cnt)) //빈 공간이고 방문하지 않았다면
            {
                cnt++;
                val = 0;
                
                CountingDFS(i, j);  //이 칸과 연결된 모든 칸의 개수를 세고 
                val %= 10;
                cnt++;
                SetDFS(i, j);       // 그 개수를 연결된 칸의 dp에 할당해준다
            }
        }
    }

    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            if(arr[i][j]) //벽인 곳에서 방문할 수 있는 위치 수 출력
            {
                cnt++;

                arr[i][j] = 0;
                cout << (GetSum(i, j)+1)%10;
                arr[i][j] = 1;
            }
            else
            {
                cout << 0;
            }
        }
        cout << "\n";
    }


    return 0;
}
