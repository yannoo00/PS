#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int arr[1000][1000];

int main(void)
{	
	string s1;
	string s2;
	
	cin >> s1; cin >> s2;
	
	int len1 = s1.length();
	int len2 = s2.length();
	
	//if(s1[0]==s2[0])
	//	arr[0][0] = 1;
	//else
	//	arr[0][0] = 0;
	
	
	bool found = false;
	for(int j=0; j<len1; j++)
	{
		if(s2[0]==s1[j] && !found)
		{
			arr[0][j] = 1;
			found = true;
		}
		else if(found)
			arr[0][j] = 1;
	}
	found = false;
	for(int i=0; i<len2; i++)
	{
		if(s1[0]==s2[i] && !found)
		{
			arr[i][0] = 1;
			found = true;
		}
		else if(found)
			arr[i][0] = 1;
	}
	
	for(int i=1; i<len2; i++)
	{
		for(int j=1; j<len1; j++)
		{
			if(s2[i]==s1[j])
			{
				arr[i][j] = arr[i-1][j-1]+1;
			}
			else
			{
				arr[i][j] = max(arr[i][j-1], arr[i-1][j]);
			}
		}
	}
	
	cout <<arr[len2-1][len1-1];
}
