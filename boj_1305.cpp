#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

string s;
int table[1000001];	//table[i] : 문자열 0부터 i까지를 놓고 봤을 때 접두사도 되고 접미사도 되는 문자열의 최대 길이
int l;

int main(void)
{
	cin >> l;
	cin >> s;
	
	int begin = 1;
	int matched = 0;
	
	while(begin + matched < l)
	{
		if(s[begin+matched] == s[matched])
		{
			matched++;
			table[begin+matched-1] = matched; //matched가 증가하면 table[i]의 i도 증가하는 것
		}
		else
		{
			if(matched == 0)
			{
				begin++;
			}
			else
			{
				begin += matched - table[matched-1];
				matched = table[matched-1];
			}
		}
	}
	cout << l-table[l-1] ;
}
