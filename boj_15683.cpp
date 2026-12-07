#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include<cmath>
#include <queue>

using namespace std;
typedef pair<int, int> pii;

int n, m, k;
int arr[9][9];
int MIN = 987654321;
vector<pii> cameras;

int dir[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };


void Fill(int r, int c, int direction, int target)
{
    //감시카메라 위치에서 시작
    while (true)
    {
        r += dir[direction][0];
        c += dir[direction][1];

        //범위 밖이면 종료
        if (r > n - 1 || r < 0 || c > m - 1 || c < 0) break;
        //벽 만나면 종료
        if (arr[r][c] == 6) break;

        //비었다면.
        if (arr[r][c] == 0) arr[r][c] = target;


        // 그 외 감시카메라거나, 다른 애가 이미 감시중이면 pass
    }
}

void Erase(int r, int c, int direction, int target)
{
    while (true)
    {
        r += dir[direction][0];
        c += dir[direction][1];

        //범위 밖이면 종료
        if (r > n - 1 || r < 0 || c > m - 1 || c < 0) break;
        //벽 만나면 종료
        if (arr[r][c] == 6) break;

        //내가 감시한 경우에만 지우기
        if (arr[r][c] == target) arr[r][c] = 0;
    }
}

/*
idx = 감시카메라 번호
cnt = 감시 성공한 빈 칸
target - cnt = 감시해야하는 빈 칸 - 감시 성공한 빈 칸 = 남은 사각지대
*/
void SetDirection(int idx, int fillNum)
{
    if (idx == k)
    {
        int cnt{ 0 };
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
               //cout << arr[i][j] << " ";

                if (arr[i][j] == 0) //사각지대 수 count 
                {
                    cnt++;
                }
            }
            //cout << endl;
        }
        //cout << endl;

        if (cnt < MIN)
        {
            MIN = cnt;
        }

        return;
    }

    /*
    종료조건: idx ==(len) 이면종료
    방향 설정하고
    배열에 감시됨 표시하고

    다음 idx로 Recursion
    */
    const int r = cameras[idx].first;
    const int c = cameras[idx].second;
    const int type = arr[r][c];

    //카메라마다 고유한 fillNum 가지고 채움. 이 카메라가 감시하는 곳은 이 카메라만 지울 수 있다 
    switch (type)
    {
        case 1:
        {
            for (int i = 0; i < 4; ++i)
            {
                Fill(r, c, i, fillNum);
                SetDirection(idx + 1, fillNum+1);
                Erase(r, c, i, fillNum);
            }
            break;
        }

        case 2:
        {
            for (int i = 0; i < 3; i += 2) // dir 0,1  2,3 수행
            {
                Fill(r, c, i, fillNum);
                Fill(r, c, i + 1, fillNum);
                SetDirection(idx + 1, fillNum + 1);
                Erase(r, c, i, fillNum);
                Erase(r, c, i + 1, fillNum);
            }
            break;
        }

        case 3:
        {
            for (int i = 0; i < 2; ++i)
            {
                for (int j = 2; j < 4; ++j)
                {
                    Fill(r, c, i, fillNum);
                    Fill(r, c, j, fillNum);
                    SetDirection(idx + 1, fillNum + 1);
                    Erase(r, c, i, fillNum);
                    Erase(r, c, j, fillNum);
                }
            }

            break;
        }

        case 4:
        {
            for (int i = 0; i < 4; ++i)
            {
                Fill(r, c, i, fillNum);
            }
            for (int i = 0; i < 4; ++i)
            {
                Erase(r, c, i, fillNum);
                SetDirection(idx + 1, fillNum + 1);
                Fill(r, c, i, fillNum);
            }
            for (int i = 0; i < 4; ++i)
            {
                Erase(r, c, i, fillNum);
            }
            break;
        }

        case 5:
        {
            for (int i = 0; i < 4; ++i)
            {
                Fill(r, c, i, fillNum);
            }
            SetDirection(idx + 1, fillNum + 1);
            for (int i = 0; i < 4; ++i)
            {
                Erase(r, c, i, fillNum);
            }
            break;
        }
    }
}


int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int tmp;
            cin >> tmp;
            arr[i][j] = tmp;

            if (1 <= tmp && tmp <= 5)
            {
                cameras.push_back({ i, j });
            }

        }
    }

    k = static_cast<int>(cameras.size());

    //camera 방향 정하기
    /*
    모든 카메라에 대해 모든 방향 점검
    카메라 하나당 최대 4가지 방향 설정 가능
    카메라는 총 8개
    모든 경우의 수 : 4^8 = 2^16 ~= 6만
    모든 경우의 수마다 칸에 표시를 해야하므로 최악+@로 가정하면 64칸을 6만번 검사할 수도 있음
    ~= 3,600,000
    */
    SetDirection(0, 11);
    cout << MIN;

    return 0;
}
