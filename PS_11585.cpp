#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

int t;
string s, pattern, rulet;
char tmp;
int table[2000001];

int Euclidean(int a, int b)
{
	if(b == 0) return a;
	
	return Euclidean(b, a % b);
}

void TableMaking(void)
{
	int Tbegin = 1, matched = 0;
	int m = pattern.size();
	
	while(Tbegin + matched < m)
	{
		if(pattern[Tbegin+matched] == pattern[matched])
		{
			matched++;
			table[Tbegin+matched-1] = matched;
		}
		else
		{
			if(matched == 0)
				Tbegin++;
			else
			{
				Tbegin += matched-table[matched-1];
				matched = table[matched -1];
			}
		}
	}
}

int main(void)
{
	cin >> t;
	
	for(int i=0; i<2; i++)
	{
		s = "";
		for(int j=0; j<t; j++)
		{
			cin >> tmp;
			s += tmp;
		}
		if(i==0)
		{
			pattern = s;
		}
		else
		{
			rulet = s;
		}
	} //rulet에서 pattern 찾기
	// if(rulet == pattern)
	// {
	// 	cout << "1/1";
	// 	return 0;
	// }
	rulet += rulet;
	rulet.pop_back();
	
	TableMaking();
	
	int begin = 0;
	int n = rulet.length();
	int m = pattern.length();
	int matched = 0;
	int cnt = 0;
	
	while(begin <= n-m)
	{
		if(matched<m && rulet[begin+matched] == pattern[matched])
		{
			matched++;
			if(matched == m)
			{
				cnt++;
			}
		}
		else
		{
			if(matched == 0)
			{
				begin++;
			}
			else
			{
				begin += (matched - table[matched-1]);
				matched = table[matched-1];
			}
		}
	}
	
	int gcf = Euclidean(t, cnt);
	cout << cnt/gcf <<"/" << t/gcf;
}
