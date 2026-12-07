#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

vector<string> v;
int r, c;
int MAX = 0;
int visited[26];

void Recursion(int row, int column, int len)
{
	if(visited[v[row][column]-65])
		return;
	else
	{
		visited[v[row][column]-65] = 1;
		
		if(MAX < len)
			MAX = len;
	}
	
	// 4방향 호출
	if(row-1>=0)
	{
		Recursion(row-1, column, len+1);
	}
	if(column-1>=0)
	{
		Recursion(row, column-1, len+1);
	}
	if(row+1<r)
	{
		Recursion(row+1, column, len+1);
	}
	if(column+1<c)
	{
		Recursion(row, column+1, len+1);
	}
	
	visited[v[row][column]-65] = 0;
}

int main(void)
{
	cin >> r >> c;
	
	string line;
	
	for(int i=0; i<r; i++)
	{
		cin>>line;
		v.emplace_back(line);
	}
	
	Recursion(0,0,1);

	cout << MAX;
}
