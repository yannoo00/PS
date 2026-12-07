#include <iostream>
#include <string>
#include <map>

using namespace std;

map<string, string> memo;
string s1, s2;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int n, m;
	cin >> n >> m;
	
	for(int i =0; i<n; i++)
	{
		cin >> s1 >> s2;
		memo.insert({s1,s2});
		
	}
	
	map<string, string>::iterator it;
	
	for(int i = 0; i<m; i++)
	{
		cin >> s1;
		it = memo.find(s1);
		cout << it->second << "\n";
			
	}
}
