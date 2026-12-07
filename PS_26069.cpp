#include <iostream>
#include <algorithm>
#include <map>
#include <string>

using namespace std;

int num=0;

int main(void)
{
	map<string, int> m;
	
	int n;
	cin >> n;
	string m1, m2;
	
	int sum =0;
	
	for(int i=0; i<n; i++)
	{
		cin >> m1 >> m2;
		
		if(m1=="ChongChong" && m.find(m1)==m.end())
		{
			m[m1]=1;
			sum++;
		}
			
		else if(m2=="ChongChong"&& m.find(m2)==m.end())
		{
			m[m2]=1;
			sum++;
		}
		
		if(m.find(m1) == m.end())
			m[m1]=0;
		if(m.find(m2) == m.end())
			m[m2]=0;
		
		if((m[m1] && !m[m2]) || (!m[m1] && m[m2]) )	
		{
			m[m1]=1;
			m[m2]=1;
			
			sum++;
		}
	}
	cout << sum;
}
