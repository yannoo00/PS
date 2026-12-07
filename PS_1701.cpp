#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

string s;
int maxi = 0;
int table[5001];

int beginer = 1;
int matched = 0;
int len;

void Tabling(string s)
{	
	while(beginer + matched < len)
	{
		if(s[beginer + matched] == s[matched])
		{
			matched++;
			
			table[beginer+ matched -1] = matched;
			
			if(matched > maxi)
				maxi = matched;
		}
		else
		{
			if(matched == 0)
				beginer ++;
			else
			{
				beginer += matched-table[matched-1];
				matched = table[matched-1];
			}
		}
	}
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	cin >> s;
	
	int n = s.length();
	string tmp;
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<5001; j++) table[j] = 0;
		
		beginer = 1;
		matched = 0;
		tmp = s.substr(i,n);
		len = tmp.length();
		
		Tabling(tmp);
	}
	
	cout << maxi;
}
