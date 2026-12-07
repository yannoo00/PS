#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <deque>

using namespace std;

int n, tmp;
stack<int> STACK;

int arr[1000000];
int times[1000001];
int NGE[1000000];
int ans[1000000];

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
		times[arr[i]]++;
		NGE[i] = -1;
	}
	
	for(int i=0; i<n; i++)
	{
		ans[i] = times[arr[i]];
	}
	
	int next;
	int cur;
	for(int idx=0; idx<n-1; idx++)
	{
		next = ans[idx+1];
		cur = ans[idx];
		
		if(cur >= next)
		{
			STACK.push(idx);
		}
		else if(cur < next) //next가 더 큰 경우(next가 오큰수)
		{
			NGE[idx] = arr[idx+1];
			while(!STACK.empty() && ans[STACK.top()]<next)
			{
//cout<<"TOP:"<<STACK.top()<<",NEXT:"<<next<<endl;	
				NGE[STACK.top()] = arr[idx+1];
				STACK.pop();
			}
		}
	}
	
	
	for(int i=0; i<n; i++) cout << NGE[i] <<" ";
}
