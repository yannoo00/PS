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

long long n, k, cnt, target;
long long combi[11][11];

vector<int> cand;

/*
digit = 현재 몇 번째 자리인지
cur = 현재 무슨 숫자인지
*/
void Recursion(int digit, int cur)
{
    if(digit == 1)
    {
        cnt++; //첫째 자리까지 결정했다면 한 경우를 만든 것
        if(cnt == target)
        {
            int len = cand.size(); // k와 같다
            for(int i=0; i<len; ++i)
            {
                cout << cand[i];
            }
        }
        return;
    }

    for(int i=0; i<=9; ++i)
    {
        if(cur > i)
        {
            cand.push_back(i);
            Recursion(digit-1, i);
            cand.pop_back();
        }
    }
}



int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    
    // Combination 계산 //
    for(int i=0; i<=10; ++i)
    {
        combi[i][0] = 1;
        combi[i][i] = 1;
        combi[i][1] = i;
    }

    for(int i=2; i<=10; ++i)
    {
        for(int j=2; j<=10; ++j)
        {
            combi[i][j] = combi[i-1][j-1] + combi[i-1][j];
        }
    }

    long long total = -1;
    for(int i=1; i<=10; ++i)
    {
        target = n - total; // i번째 자리수에서 몇 번 째 숫자인지 계산해두기
        total += combi[10][i];    // 10Ci에서 0이 맨 앞에 오는 경우 빼기(0 제외 9개 중에서, 한 칸을 뺀 i-1개 고르기)
    
        if(n <= total)
        {
            k = i; // 답은 i 자리수의 target번째 숫자

            break;
        }
    }
//cout << k << endl;
//cout << target << endl;
    if(n<10)
    {
        cout << n;
        return 0;
    }
    else if(n > total)
    {
        cout << -1;
        return 0;
    }

    //맨 앞자리 숫자만 넣고 Recursion 
    for(int i=1; i<=9; ++i)
    {
        cand.push_back(i);
        Recursion(k, i);
        cand.pop_back();
    }

    return 0;
}
