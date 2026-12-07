#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

int n;
string directory, tmp;
vector<string> v;

class Node
{
public:
	map<string, Node*> children;
	
public:
	void Insert(vector<string> v, int idx)
	{
		if(idx == v.size())
			return;
		
		if(children[v[idx]] == NULL)
			children[v[idx]] = new Node();
		children[v[idx]]->Insert(v, idx+1);
	}
	
	void DFS(int depth)
	{
		for(auto &iter : children)
		{
			for(int i=0; i<depth; i++)
			 cout << " ";
			cout << iter.first << "\n";
			iter.second->DFS(depth+1);
		}
	}
};

int main(void)
{
	cin >> n;
	
	Node* Root = new Node();
	
	for(int i=0; i<n; i++)
	{
		v.clear();
		tmp ="";
		cin >> directory;
		for(int j=0; j<=directory.size(); j++)
		{
			if(j == directory.size() || directory[j] == '\\')
			{
				v.push_back(tmp);
				tmp = "";
			}
			else
				tmp += directory[j];
		}
		
		Root->Insert(v, 0);
	}
	
	Root->DFS(0);
}
