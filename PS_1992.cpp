#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, tmp, PREV;
string s;
string ans;

bool complete = true;
int arr[64][64];

void Recursion(int row1, int row2, int col1, int col2)
{
	PREV = arr[row1][col1];
	complete = true;
	for(int i=row1; i<= row2; i++)
	{
		for(int j=col1; j<=col2; j++)
		{
			if(PREV != arr[i][j])
			{
				complete = false;
				break;
			}
			PREV = arr[i][j];
		}
	}
	if(complete)
	{
		ans += (PREV+'0');
		return;
	}
	
	ans += '(';
	
	Recursion(row1, (row1+row2)/2, col1, (col1+col2)/2 );
	Recursion(row1, (row1+row2)/2, (col1+col2)/2+1, col2);
	Recursion((row1+row2)/2+1, row2, col1, (col1+col2)/2);
	Recursion((row1+row2)/2+1, row2, (col1+col2)/2+1, col2);
	
	ans += ')';
}

int main(void)
{
	cin >> n;	
	
	for(int i=0; i<n; i++)
	{
		cin >> s;
		for(int j=0; j<n; j++)
		{
			arr[i][j] = s[j]-'0';
		}
	}
	
	Recursion(0,n-1,0,n-1);
	cout << ans;
}
