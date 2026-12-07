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

using namespace std;

string str; // 길이 최대 2500.

bool isPalindrome[2500][2500];
int dp[2500];

int main(void)
{   
    cin >> str;
    int len = str.length();


    for(int i=0; i<len; ++i)
    {
        isPalindrome[i][i] = true; //한 글자일 때는 무조건 true

        if(str[i] == str[i+1] && (i<len-1)) // 두 글자일 때 체크
        {
            isPalindrome[i][i+1] = true;
        }
    }

    //일단 범위 3부터 len까지(1, 2는 앞에서 계산 했음)
    for(int bound=3; bound <= len; ++bound)
    {
        for(int s = 0; s <= len-bound; ++s)
        {
            int e = s+bound-1;
            
            if(isPalindrome[s+1][e-1] && (str[s] == str[e])) //내 안쪽이 pal이고, 양 끝 문자가 같으면 나도 pal
            {
                isPalindrome[s][e] = true;
            }
            
        }
    }

    
    
    for(int i=0; i<len; ++i)
    {
        dp[i] = i+1;
        for(int j = 0; j<=i; ++j)
        {
            if(isPalindrome[j][i])
            {
                dp[i] = min(dp[i], dp[j-1]+1);
            }
        }
    }


    cout << dp[len-1];

    return 0;
}
