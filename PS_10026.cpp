#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>

using namespace std;

int n;
string s;
int paint[100][100]; //n*n문자
int visited[100][100];
int visited_b[100][100];
int direction[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

void DFS(int r, int c)
{
    visited[r][c] = 1;
 
    for(int i=0; i<4; i++)
    {
        int nxt_r = r+direction[i][0];
        int nxt_c = c+direction[i][1];

    if(nxt_r >= n || nxt_c >= n || nxt_r <0 || nxt_c < 0)
        continue;
    if(visited[nxt_r][nxt_c] == 1)
        continue;
    if(paint[nxt_r][nxt_c] != paint[r][c])
        continue;

    DFS(nxt_r, nxt_c);
    }
}

void DFS_b(int r, int c)
{
    visited_b[r][c] = 1;
 
    for(int i=0; i<4; i++)
    {
        int nxt_r = r+direction[i][0];
        int nxt_c = c+direction[i][1];

    if(nxt_r >= n || nxt_c >= n || nxt_r <0 || nxt_c < 0)
        continue;
    if(visited_b[nxt_r][nxt_c] == 1)
        continue;
    
    if(paint[nxt_r][nxt_c] == paint[r][c])
        DFS_b(nxt_r, nxt_c);
    else if(paint[nxt_r][nxt_c] == 'R'-'0' && paint[r][c] == 'G'-'0' || paint[nxt_r][nxt_c] == 'G'-'0' && paint[r][c] =='R'-'0')
        DFS_b(nxt_r, nxt_c);
    }
}

int main()
{    
	cin >> n;

	for(int i=0; i<n; i++)
	{
	 	cin >> s;
		for(int j=0; j<n; j++)
		{
			paint[i][j] = s[j]-'0';
		}
	}

	int section = 0;
	int section_b = 0;

	for(int i=0; i<n; i++)
	{
	 	for (int j=0; j<n; j++)
		{
	 		if(!visited[i][j])
			{
	 			section++;
				DFS(i, j);
	 		}
	 	}
	}
		 for(int i=0; i<n; i++)
	 	{
	 		for (int j=0; j<n; j++)
	 		{
	 			if(!visited_b[i][j])
	 			{
	 				section_b++;
	 				DFS_b(i, j);
	 			}
			}
	}

	cout << section << endl;
	cout << section_b;
}
