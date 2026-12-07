#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <set>

using namespace std;

set<string> room;
int num=0;

int main(void)
{
	int n;
	cin >> n;
	
	string s;
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		
		if(s == "ENTER")
		{
			room.clear();
		}
		else
		{
			if(room.find(s)==room.end())
			{
				room.insert(s);
				num++;
			}
			 else
				continue;
		}
	}
	
	cout << num;
}
