#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

int t, n;
bool consistency = true;
string number;

class Node
{
public:
	Node* children[10];	
	bool terminal = false;
	
public:
	void Insert(string num, int idx)
	{
		if(idx == num.length()) // 입력의 끝까지 찾은 경우 -> 종료
		{
			terminal = true;
			return;
		}
		else if(terminal)
		{
			consistency = false;
			return;
		}
		
		if(children[num[idx]-'0'] != NULL && idx == num.length()-1)
		{
			consistency = false;
			return;
		}
		
		if(children[num[idx]-'0'] == NULL)
			children[num[idx]-'0'] = new Node();
		
		children[num[idx]-'0']->Insert(num, idx+1);
	}
};

int main(void)
{
	cin >> t;
	for(int time = 0; time<t; time++)
	{
		consistency = true;
		Node* Root = new Node();
		
		cin >> n;
		for(int i=0; i<n; i++)
		{
			cin >> number;
			Root->Insert(number, 0);
		}
		
		if(consistency)
			cout << "YES\n";
		else
			cout<<"NO\n";
	}
}
