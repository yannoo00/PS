#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, k, tmp;
int arr[500];
int dpLen[500];
int dpCnt[500];
vector<int> v;
vector<pair<int, int>> longest;

int MAX = 0;

int LIS(int start)
{
	if(dpLen[start]>0)
		return dpLen[start];
	
	dpLen[start] =1;
	
	for(int next = start+1; next<n; ++next)
	{
		if(arr[start] < arr[next])
			dpLen[start] = max(dpLen[start], LIS(next)+1);
	}	
	return dpLen[start];
}

int Count(int start)
{
	if(LIS(start) == 1)
		return 1;
	if(dpCnt[start]>-1)
		return dpCnt[start];
	
	dpCnt[start] = 0;
	for(int next = start+1; next<n; next++)
	{
		if( (arr[start] < arr[next]) && LIS(start)==LIS(next)+1 )
			dpCnt[start] = min(1000000001, dpCnt[start]+Count(next));
	}
	
	return dpCnt[start];
}

void Reconstruct(int start, int skip) // start에서 시작하는 LIS중 사전 순으로 skip개 건너뛴 수열 반환
{
	v.push_back(arr[start]);
	
	vector<pair<int, int>> candidates;
	
	for(int next = start+1; next<n; next++)
	{
		if(arr[next] > arr[start] && LIS(next)+1 == LIS(start))
			candidates.push_back(make_pair(arr[next], next));
	}
	sort(candidates.begin(), candidates.end());
	
	for(int i=0; i<candidates.size(); i++)
	{
		int idx = candidates[i].second;
		int cnt = Count(idx);
		if(cnt <= skip)
			skip -= cnt;
		else
		{
			Reconstruct(idx, skip);
			break;
		}
	}
}

int main(void)
{
	cin >> n >> k;

	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
		dpCnt[i] = -1;
	}
	
	int value;
	for(int i=0; i<n; i++)
	{
		value = LIS(i);
		if(MAX < value)
			MAX = value;
	}
	for(int i=0; i<n; i++)
	{
		Count(i);
	}
	
	
	int starting_idx=0;
	
	for(int i=0; i<n; i++)
	{
		if(dpLen[i]==MAX)
		{
			longest.push_back(make_pair(arr[i],i));
		}	
	}
	sort(longest.begin(), longest.end());//값 순서대로 정렬
	
	int checker = k;
	bool started = false;
	for(int i=0; i<longest.size(); i++)
	{
		if(Count(longest[i].second)>=checker)
		{
			starting_idx = longest[i].second;
			Reconstruct(longest[i].second, checker-1);
			started = true;
			break;
		}
		else
			checker -= Count(longest[i].second);
	}
	if(!started)
	{
		cout << -1;
		return 0;
	}
	
	
	for(int i=0; i<v.size(); i++)
	{
		cout << v[i] <<" ";
	}
	
}
