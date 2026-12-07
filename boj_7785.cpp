#include <iostream>
#include <algorithm>
#include <string>
#include <set>

using namespace std;

int main(void)
{
	ios_base::sync_with_stdio(false);  cin.tie(NULL);
	
	int n;
	cin >> n;
	
	string name;
	string state;
	
	set<string> tag;
	
	for(int i=0; i<n; i++)
	{
		cin >> name >> state;
		
		if(state == "enter")
		{
			tag.insert(name);
		}
		else if(state == "leave")
		{
			tag.erase(tag.find(name)); 
		}
	}
	
	//sort(tag.begin(), tag.end());
	
	for(auto iter = tag.rbegin(); iter != tag.rend(); iter++)
	{
		cout << *iter << "\n";
	}
}
