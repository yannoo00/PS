#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

#include<regex> //정규식 라이브러리;

using namespace std;

string s;
int t, n, cur;
bool ans = true;

//(100+1+ | 01)+

//type1
// 1 -> 00 -> 0 (반복 0.. 0.. 0..)
//         -> 1 -> 0 -> (새로운 시작 type2)
//              -> 1 -> (반복)

//type 2
// 0 -> 1 -> 0 (새로운 시작 type2)
//         -> 1 (새로운 시작 type1)

bool type1 = false;
bool type2 = false;

regex re("(100+1+|01)+");

int main()
{   
	 cin >> t;
	 for(int test=0; test<t; test++)
	 {
	 ans = true;
	 cin >> s;

	 ans = regex_match(s, re);

	 if(ans)
	 cout << "YES\n";
	 else
	 cout << "NO\n";
	 }
}
