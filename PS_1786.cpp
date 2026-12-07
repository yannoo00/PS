#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

string t, p;
int table[1000001];
vector<int> ans;

void TableMaking(void)
{
	int Tbegin = 1, matched = 0;
	int m = p.size();
	
	while(Tbegin + matched < m)
	{
		if(p[Tbegin+matched] == p[matched])
		{
			matched++;
			table[Tbegin+matched-1] = matched;
		}
		else
		{
			if(matched == 0)
			{
				Tbegin++;
			}
			else
			{
				Tbegin += matched - table[matched-1];
				matched = table[matched-1];
			}
		}
	}
}

int main(void)
{
	getline(cin, t);
	//cin.ignore();
	getline(cin, p);
	
	TableMaking();
	
	int n = t.size();
	int m = p.size();
	int begin = 0;
	int matched = 0;
	
	while(begin <= n-m)
	{
		if(matched<m && t[begin+matched] == p[matched])
		{
			matched++;
			if(matched == m)
			{
				ans.push_back(begin);
			}
		}
		else
		{
			if(matched==0)
				begin++;
			else
			{
				begin += (matched - table[matched-1]);
				matched = table[matched-1];
			}	
		}
	}
	
	cout << ans.size() << endl;
	for(int i=0; i<ans.size(); i++)
		cout << ans[i]+1 << " ";
}
