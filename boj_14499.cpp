
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;


int n, m, x, y, k;
int arr[21][21];
int dir[5][2] = {{0,0},{0,1},{0,-1},{-1,0},{1,0}}; //0,동,서,북,남
int dice[7];
int moving[1001];

//주사위 굴리는 것을 구현 -> 굴리면 면의 위치가 변함 
int og1;
int og2;
int og3;
int og4;
int og5;
int og6;

void Roll(int dir)
{
    switch (dir)
    {        
        case 1: //동

            dice[1] = og4;
            dice[3] = og1;
            dice[4] = og6;
            dice[6] = og3;

            break;
        
        case 2: //서

            dice[1] = og3;
            dice[3] = og6;
            dice[4] = og1;
            dice[6] = og4;

            break;

        case 3: //남

            dice[2] = og6;
            dice[1] = og2;
            dice[5] = og1;
            dice[6] = og5;
        
            break;

        case 4: //북

            dice[2] = og1;
            dice[1] = og5;
            dice[5] = og6;
            dice[6] = og2;
        
            break;
    }

    cout << dice[1]<<"\n";
}



int main()
{   
    iostream::sync_with_stdio(false); 
    cin.tie(NULL);

    // x, y 는 주사위의 시작 좌표
    cin >> n >> m >> x >> y >> k;

    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            cin >> arr[i][j];
        }
    }

    int roll;
    for(int i=0; i<k; ++i)
    {
        cin >> roll;
        int next_x = x+dir[roll][0];
        int next_y = y+dir[roll][1];
        
        if(next_x < 0 || next_x >=n || next_y <0 || next_y >=m) continue;

        og1 = dice[1];
        og2 = dice[2];
        og3 = dice[3];
        og4 = dice[4];
        og5 = dice[5];
        og6 = dice[6];
        Roll(roll);

        if(arr[next_x][next_y])
        {
            dice[6] = arr[next_x][next_y];
            arr[next_x][next_y] = 0;
        }
        else
        {
            arr[next_x][next_y] = dice[6];
        }

        x = next_x;
        y = next_y;
    }

    return 0;
}
