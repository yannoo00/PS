#include <iostream>
#include <algorithm>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, l, ans;
int arr[101][101];
int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
bool occupied[101][101];

/*
dir = 체크해야하는 방향
r, c = 체크를 시작하는 좌표
*/
bool CheckValid(int r, int c, int direction, int height)
{
    int next_r = r;
    int next_c = c;
    int cnt = 0;
    bool result = false;

    // next로 이동했는데 아직 경사로 설치 가능하다는 것이므로 cnt++
    // L만큼 설치했으면 종료
    while(0 <= next_r && next_r < n && 0 <= next_c && next_c < n)
    {
        if(height != arr[next_r][next_c])
            break;
        if(occupied[next_r][next_c])
            break;

        occupied[next_r][next_c] = true;
        cnt++;
        
        if(cnt == l)
        {
            result = true;
            break;
        }

        next_r += dir[direction][0];
        next_c += dir[direction][1];
    }

    return result;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> l;
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<n; ++j)
        {
            cin >> arr[i][j];
        }
    }
    
    //모든 행 l to r 검사
    for(int i=0; i<n; ++i)
    {
        bool passable = true;
        memset(occupied, 0, sizeof(occupied));
        for(int j=0; j<n-1; ++j)
        {
            int cur = arr[i][j];
            int next = arr[i][j+1];
            int diff = arr[i][j] - arr[i][j+1];
        
            if(diff > 1 || diff < -1) 
            {
                passable = false;
                break;
            }
            //내가 더 높으니까 나 다음부터 검사
            if(diff == 1)
            {
                passable = CheckValid(i, j+1, 3, next);
                if(!passable) break;
            }
            // 내가 더 낮으니까 나부터 검사
            else if(diff == -1)
            {
                passable = CheckValid(i, j, 2, cur);
                if(!passable) break;
            }
        }

        if(passable)
        {
            ans++;
        }
    }

    //모든 열 top down 검사
    for(int j=0; j<n; ++j)
    {
        bool passable = true;        
        memset(occupied, 0, sizeof(occupied));
        for(int i=0; i<n-1; ++i)
        {
            int cur = arr[i][j];
            int next = arr[i+1][j];
            int diff= cur - next;

            if(diff > 1 || diff < -1)
            {
                passable = false;
                break;
            }
            //내가 더 높으니까 내 아래부터 검사
            if(diff == 1)
            {
                passable = CheckValid(i+1, j, 1, next);
                if(!passable) break;

            }
            // 내가 더 낮으니까 나부터 검사
            else if(diff == -1)
            {
                passable = CheckValid(i, j, 0, cur);
                if(!passable) break;
            }
        }

        if(passable)
        {
            ans++;
        } 
    }

    cout << ans;    

    return 0;
}
