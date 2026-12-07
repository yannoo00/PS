#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n;
int edge[100][100];
int visited[100][100];

void DFS(int start, int cur)
{
//cout<<"called";    
	 //visited[start][cur] = 1;

	 for(int i=0; i<n; i++)
	 {
	 if(edge[cur][i] == 1 && visited[start][i]==0)
	 {
	 visited[start][i] = 1;
	 DFS(start, i);
	 }
	 }
}

int main()
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 cin >> edge[i][j];
	 }
	 }

	 for(int i=0; i<n; i++)
	 {
	 DFS(i, i);
	 }

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 cout << visited[i][j] <<" ";
	 }
	 cout << "\n";
	 }
}
