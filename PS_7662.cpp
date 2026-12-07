#include <iostream>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

map<int, int> m;
int k;
string s;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int t;
	cin >> t;
	
	for(int i = 0; i < t ; i++)
	{
		int n;
		cin >> n;
		
		m.clear();
		
		for(int j=0; j<n; j++)
		{
			cin >> s >> k;
			
			if(s=="I")
			{
				if(m.find(k)==m.end())
				{
					m.insert({k,1});
				}
				else
				{
					m[k]++;
				}
			}
			else if(s=="D")
			{
				if(m.empty())
					continue;
				else
				{
					if(k == -1)
					{
						if(m.begin()->second >1)
							m.begin()->second--;
						else // 1 이라면
							m.erase(m.begin());
					}	
					else if(k == 1)
					{
						if(m.rbegin() -> second >1)
							m.rbegin() -> second = m.rbegin() -> second-1;
						else // 1 이라면
							m.erase(--m.end());
					}
				}
			}
		}
		
		if(m.empty())
			cout << "EMPTY\n";
		else
		{
			int ans = m.rbegin()->first; 
			cout << ans << " " << m.begin()->first <<"\n";
		}
	}
}
