#include <iostream>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

int t, f;
int parent[200001];
int numbers[200001];
string s1, s2;

int Find(int node)
{
	if(node == parent[node])
	{
		return node;
	}
	
	return parent[node] = Find(parent[node]);
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> t;
	for(int test = 0; test < t; test++)
	{
		for(int i=0; i<=200001; i++)
		{
			parent[i] = i;
			numbers[i] = 1;
		}
		map<string, int> sns;
		int cnt = 1;
		
		cin >> f;
		for(int i=0; i<f; i++)
		{
			cin >> s1 >> s2;
			auto iter1 = sns.find(s1);
			auto iter2 = sns.find(s2);
			
			if(iter1 == sns.end())
			{
				sns[s1] = cnt++;
			}
			if(iter2 == sns.end())
			{
				sns[s2] = cnt++;	
			}
			int node1 = sns[s1];
			int node2 = sns[s2];
			int p1 = Find(node1);
			int p2 = Find(node2);
			
			if(p1 != p2)
			{
				parent[p2] = p1;
				numbers[p1] += numbers[p2];
			}
			
			cout << numbers[p1] <<"\n";
		}
	}
}
