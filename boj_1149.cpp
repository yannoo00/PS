#include <iostream>
#include <algorithm>

using namespace std;
int arr[1001][3];
int visited[1001][3];
int n;

int Recursion(int row, int column)
{
	if(row == n-1)
		return arr[row][column];
	
	if(visited[row][column]!=0)
		return visited[row][column];
	
	int a, b;
	
	if(column == 0)
	{
		a = Recursion(row+1, 1);
		b = Recursion(row+1, 2);
		if(a<b)
		{
			visited[row][column] = a + arr[row][column];
			return a + arr[row][column];
		}
		else
		{
			visited[row][column] = b + arr[row][column];
			return b + arr[row][column];	
		}
	}
	
	else if(column == 1)
	{
		a = Recursion(row+1, 0);
		b = Recursion(row+1, 2);
		if(a<b)
		{
			visited[row][column] = a + arr[row][column];
			return a + arr[row][column];
		}
		else
		{
			visited[row][column] = b + arr[row][column];
			return b + arr[row][column];	
		}		
	}
	
	else
	{
		a = Recursion(row+1, 0);
		b = Recursion(row+1, 1);
		if(a<b)
		{
			visited[row][column] = a + arr[row][column];
			return a + arr[row][column];
		}
		else
		{
			visited[row][column] = b + arr[row][column];
			return b + arr[row][column];	
		}		
	}
}

int main(void)
{
	cin >> n;
	
	
	for(int i = 0; i<n; i++)
	{
		for(int j= 0; j<3; j++)
		{
			cin >> arr[i][j];
		}
	}
	
	
	int A, B; // A = min
	int A_idx, B_idx;
	
	int first[3];
	first[0] = arr[0][0]; first[1] = arr[0][1]; first[2]=arr[0][2];
	
	sort(first, first+3);
	A = first[0]; B = first[1];
	
	for(int i=0;i<3;i++)
	{
		if(arr[0][i]==A)
			A_idx = i;
		if(arr[0][i]==B)
			B_idx = i;
	}
	
	int first1, sec1;
	
	first1 = Recursion(0, A_idx);
	if(A_idx == B_idx)
	{
		B_idx+=1;
		if(B_idx>2)
			B_idx-=2;
	}
	sec1 = Recursion(0, B_idx);
	
	//cout << A_idx << "\n" << B_idx << "\n";
	
	if(first1 < sec1)
		cout << first1;
	else
		cout << sec1;
		
}
