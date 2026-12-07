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
#include <set>

using namespace std;

string s;
deque<int> state[5]; //[5][8] -> 0(12시), 1, 2(3시), 3, 4, 5, 6(9시), 7
int n;


void Rotate(int num, int direction, int prev)
{
    if(num < 1 || num > 4) return;

    //내 옆에 애도 회전 가능한 조건이면 호출
    if(num-1 != prev && num-1 >= 1 && state[num-1][2] != state[num][6])
    {
        Rotate(num-1, direction*-1, num);
    }
    if(num+1 != prev && num+1 <= 4 && state[num+1][6] != state[num][2])
    {
        Rotate(num+1, direction*-1, num);
    }   

    if(direction == 1)
    {
        int cand = state[num].back();
        state[num].pop_back();
        state[num].push_front(cand);
    }
    else
    {
        int cand = state[num].front();
        state[num].pop_front();
        state[num].push_back(cand);
    }
}



int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    for(int i=1; i<=4; ++i)
    {
        cin >> s;
        for(int j=0; j<8; ++j)
        {
            int tmp = s[j] - '0';
            state[i].push_back(tmp);
        }
    }
    

    cin >> n;
    int num, direction;
    for(int i=0; i<n; ++i)
    {
        cin >> num >> direction; 
        
        Rotate(num, direction, 0);
    }


    int ans= 0;
    for(int i=1; i<=4; ++i)
    {
        if(state[i][0]) ans += (1<<(i-1));
    }
    cout << ans;

    return 0;
}
