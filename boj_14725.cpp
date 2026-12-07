#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

int t, num;
string food;

class Node
{
public:
	map<string, Node*> children;	
	
public:
	void Insert(vector<string> foods, int idx)
	{
		if(idx == foods.size()) // 입력의 끝까지 찾은 경우 -> 종료
			return;
		if(children.find(foods[idx]) == children.end())
			children[foods[idx]] = new Node();
		
		children[foods[idx]]->Insert(foods, idx+1);
	}
	void DFS(int depth, string ans)
	{
		for(int i=0; i<depth; i++)
			cout << "--";
		if(depth!=-1)
			cout << ans << "\n";
		
		for(auto &item : children)
		{
			item.second->DFS(depth+1, item.first);
		}
	}
};

int main(void)
{
	cin >> t;
	
	Node* Root = new Node();
	
	for(int times = 0; times<t; times++)
	{
		vector<string> v;
		cin >> num;
		for(int i=0; i<num; i++)
		{
			cin >> food;
			v.push_back(food);
		}
		Root->Insert(v, 0);
	}
	
	Root->DFS(-1, "");
}
