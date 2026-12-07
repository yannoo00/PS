#include <iostream>
#include <string>

using namespace std;

int n, m, type, c1, c2;
int parent[1000001];

int Find(int content)
{
	if(parent[content] == content)
		return content;
	
	return parent[content] = Find(parent[content]);
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	cin >> n >> m;
	
	for(int i=1; i<=n; i++) parent[i] = i;
	
	for(int i=0; i<m; i++)
	{
		cin >> type >> c1 >> c2;
		
		int p1 = Find(c1);
		int p2 = Find(c2);
		
		if(!type)
		{	
			parent[p2] = p1;
		}
		else
		{
			if(p1 == p2)
				cout << "YES\n";
			else
				cout<<"NO\n";
		}
	}
}
