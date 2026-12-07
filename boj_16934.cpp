#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int n;
string s;

class Node
{
public:
	Node* children[26];
	int terminal = 0;
	
public:
	void Insert(string& name, int idx, bool find)
	{
		if(idx == name.length())
		{
			terminal++;
			
			if(!find)
			{
				cout << name;
				if(terminal > 1)
					cout << terminal;
				cout << "\n";
			}
			return;
		}
		
		if(children[name[idx]-'a'] == NULL)
		{
			children[name[idx]-'a'] = new Node();
			if(!find)
			{
				for(int i=0; i<=idx; i++)
				{
					cout << name[i];
				}
				cout << "\n";
			}
			find = true;
		}
			
		children[name[idx]-'a']->Insert(name, idx+1, find);
	}
};

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n;
	
	Node* Root = new Node();
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		Root->Insert(s, 0, false);
	}
}
