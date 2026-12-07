#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

string s;
int len;
int table[1000001];

int gcd(int a, int b)
{
	if(b == 0)
		return a;
	
	return gcd(b, a%b);
}

void TableMaking(string tmp)
{
	int begin = 1;
	int matched = 0;
	
	while(begin+matched < len)
	{
		if(tmp[matched] == tmp[begin+matched])
		{
			matched++;
			table[begin + matched-1] = matched;
		}
		else
		{
			if(matched == 0)
				begin ++;
			else
			{
				begin += matched - table[matched - 1];	
				matched = table[matched - 1];
			}
		}
	}
}

int main(void)
{
	while(true)
	{
		cin >> s;
		if(s == ".")
			break;
		
		len = s.length();
		for(int i=0; i<1000001; i++) table[i] = 0;
		
		TableMaking(s);
		
		if(table[len-1] >= len/2)
		{
			if(len%(len-table[len-1]) != 0)
			{
				cout << 1 << "\n";
			}
				
			else
				cout << len / gcd(len, table[len-1]) << "\n";
		}
		else
		{
			cout << 1 << "\n";
		}
	}
}
