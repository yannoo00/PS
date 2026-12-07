#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

long long int n, c, w, ans;
int stuff[30];
vector<long long int> Left;
vector<long long int> Right;

void LeftSearch(int prev, long long int sum)
{
	if(sum <= c)
	{
		Left.push_back(sum);
	}
	
	for(int i=prev+1; i<n/2; i++)
	{
		if(sum + stuff[i] <= c)
		{
			LeftSearch(i, sum+stuff[i]);
		}
	}
}
void RightSearch(int prev, long long int sum)
{
	if(sum <= c)
	{
		Right.push_back(sum);
	}
	
	for(int i=prev+1; i<n; i++)
	{
		if(sum + stuff[i] <= c)
		{
			RightSearch(i, sum+stuff[i]);
		}
	}	
}

int main(void)
{
	cin >> n >> c;
	
	for(int i=0; i<n; i++)
	{
		cin >> w;
		stuff[i] = w;
	}
	
	for(int i=0; i<n/2; i++)
		LeftSearch(i, stuff[i]);
	for(int i=n/2; i<n; i++)
		RightSearch(i, stuff[i]);
	
	sort(Left.begin(), Left.end());

	
	long long int key, index;
	vector<long long int>::iterator iter;
	for(int i=0; i<Right.size(); i++)
	{
		iter = upper_bound(Left.begin(), Left.end(), c-Right[i]);
		ans += (iter - Left.begin());
	}
	cout << ans + Right.size() + Left.size() +1;
}
