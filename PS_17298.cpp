#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <deque>

using namespace std;

int n, tmp;
stack<int> STACK;

int arr[1000000];
int NGE[1000000];

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
		NGE[i] = -1;
	}
	
	
	int next;
	int cur;
	for(int idx=0; idx<n-1; idx++)
	{
		next = arr[idx+1];
		cur = arr[idx];
		
		if(cur >= next)
		{
			STACK.push(idx);
		}
		else if(cur < next) //next가 더 큰 경우(next가 오큰수)
		{
			NGE[idx] = next;
			while(!STACK.empty() && arr[STACK.top()]<next)
			{
				NGE[STACK.top()] = next;
				STACK.pop();
			}
		}
	}
	
	
	for(int i=0; i<n; i++) cout << NGE[i] <<" ";
}
