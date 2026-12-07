#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <stack>

using namespace std;

int arr[1001][1001];
int MAX;

string s1;
string s2;
int len1;
int len2;
stack<char> box;

int m_row=0; 
int m_column=0;	
int cur_value;

int main(void)
{	
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> s1;
	cin >> s2;
	
	len1 = s1.length();
	len2 = s2.length();
	
	
	bool found = false;

	
	for(int j=0; j<len1; j++)
	{
		if(s2[0]==s1[j] && !found)
		{
			arr[0][j] = 1;
			m_column = j;
			m_row = 0;
			found = true;
			MAX = 1;	
		}
		else if(found)
		{
			arr[0][j] = 1;
		}
			
	}
	found = false;
	for(int i=0; i<len2; i++)
	{
		if(s1[0]==s2[i] && !found)
		{
			arr[i][0] = 1;
			m_column = 0;
			m_row = i;
			found = true;
			MAX = 1;
		}
		else if(found)
		{
			arr[i][0] = 1;
		}
	}

	for(int i=1; i<len2; i++)
	{
		for(int j=1; j<len1; j++)
		{
			if(s2[i]==s1[j])
			{
				arr[i][j] = arr[i-1][j-1]+1;
				
				if(arr[i][j]>MAX)
				{
					MAX = arr[i][j];
					m_row = i;
					m_column = j;		
				}				
			}
			else
			{
				arr[i][j] = max(arr[i][j-1], arr[i-1][j]);
			}
		}
	}
	
	

	cout <<arr[len2-1][len1-1] <<"\n";
	cur_value = arr[len2-1][len1-1];

	int new_r = m_row;
	int new_c = m_column;	

	while(cur_value>0)
	{
		for(int i = new_r; i>=0; i--)
		{
			if(arr[i][new_c]<cur_value)
				break;
			for(int j = new_c; j>=0; j--)
			{
				if(cur_value == arr[i][j])
				{
					new_r = i; 
					new_c = j;
				}
			}
		}		
		box.push(s1[new_c]);
		cur_value--;
		
		new_r--; new_c--;
	}
	
	while(!box.empty())
	{
		cout << box.top();
		box.pop();
	}
}
