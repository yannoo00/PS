#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

int tree[4000001];
int a, b, c, n;

void Amend(int begin, int end, int idx)
{
//cout<<"begin:"<<begin<<" end:"<<end<<" idx:"<<idx<<endl;	
	int mid = (begin+end)/2;	
	
	if(begin > end) return;
	if(b<begin || end<b) return;
	if(begin == end)
	{
		tree[idx] +=c;
		return;
	}
	else
	{
		tree[idx] += c;
		Amend(begin, mid, idx*2);
		Amend(mid+1, end, idx*2+1);
	}
}

void Find(int begin, int end, int idx)
{
//cout << "idx:"<<idx<<endl;	
	tree[idx]--;
	
	if(begin == end)
	{
		cout << begin << "\n";
		return;
	}
	
	int mid = (begin + end)/2;
	int left = tree[idx*2];
	int right = tree[idx*2+1];
	if(left >= b)
		Find(begin, mid, idx*2);
	else
	{
		b -= left;
		Find(mid+1, end, idx*2+1);
	}
}

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);

	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> a >> b;
		
		if(a==2)
		{
			cin >> c;
			Amend(1, 1000000, 1);
		}
		else // a==1
		{
			Find(1, 1000000, 1);
		}
	}
	
}
