#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <map>

using namespace std;

int arr[100001];
map<pair<int, int>, int> tree; // map에는 idx를 저장

int begin_query, end_query, ans, n, m, type;

int TreeMaking(int begin, int end) // idx를 return(begin~end포함)
{
	int mid = (begin+end)/2;
	if(begin == end)
	{
		tree[{begin, begin}] = begin;
		return begin;
	}
	
	int front = TreeMaking(begin, mid);
	int back = TreeMaking(mid+1, end);
	
	if(arr[front]>arr[back])
	{
		return tree[{begin, end}] = back;
	}
	if(arr[front]<arr[back])
	{
		return tree[{begin, end}] = front;
	}
	else
	{
		return tree[{begin, end}] = min(front, back);
	}
}

int Searching(int begin, int end)
{
	int mid = (begin + end)/2;
	if( begin > end_query || end < begin_query ) // 완전히 벗어날 때
	{
		return 0;
	}
	if( begin >= begin_query && end <= end_query) // 완전히 정답 구간에 포함될 때 
	{
		return tree[{begin, end}]; //tree에 저장된 값은 idx 값이다.
	}
	else //완전히 정답구간을 포함할 때 (혹은 걸칠 때)
	{	
		int front = Searching( begin, mid );
		int back = Searching( mid+1, end );
		if(arr[front] < arr[back])
			return front;
		if(arr[back] < arr[front])
			return back;
		else
			return min(front, back);
	}
}

int Amend(int target_idx, int begin, int end)
{
	if(target_idx < begin || target_idx > end)
		return tree[{begin, end}];
	
	if(begin == end)
		return begin;
	
	int mid = (begin+end)/2;
	int front = Amend(target_idx, begin, mid);
	int back = Amend(target_idx, mid+1, end);
	
	if(arr[front] < arr[back])
		return tree[{begin, end}] = front;
	else if(arr[back] < arr[front])
		return tree[{begin, end}] = back;
	else
		return tree[{begin, end}] = min(front, back);
	
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n;
	arr[0] = 1987654321;
	
	for(int i=1; i<=n; i++)
	{
		cin >> arr[i];
	}
	
	TreeMaking(1, n);
	
	cin >> m;
	
	for(int i=0; i<m; i++)
	{
		cin >> type >> begin_query >> end_query;
		
		if(type==1)
		{
			arr[begin_query] = end_query;
			Amend(begin_query, 1, n);
			continue;
		}
		
		cout << Searching(1, n) <<"\n";
	}
}
