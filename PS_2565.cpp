#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) 
{
	int n;
	cin >> n;
	
	
	vector<pair<int, int>> vec;
	
	int l,r;
	
	for(int i=0;i<n;i++)
	{
		cin >> l >> r;
		vec.emplace_back(make_pair(l, r));
	}
	
	int num=0;
	sort(vec.begin(), vec.end()); // first 기준으로 정렬
	
	int sum[100] = { };
		
	sum[0] = 1;
	
	int arr[n] = {};
	
	for(int i= 0; i<n;i++)
		arr[i] = vec[i].second;
	
	
	for(int i= 1; i<n;i ++)
	{
		int MAX = 0;
		
		for(int j =i-1; j>=0; j--)
		{
			if(arr[j]<arr[i] && sum[j] > MAX)
				MAX = sum[j];
		}
		sum[i] = MAX + 1;
	}
	
	int ans = 0;
	for(int i=0;i<n;i++)
	{
		if(sum[i]>ans)
			ans = sum[i];
	}
	
	cout << n - ans; 	

}
