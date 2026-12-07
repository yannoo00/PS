#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int n, x, tmp, MAX, MAX_idx;
vector<int> v;

void Exchange(int idx)
{
	if(idx>=n)
		return;
	
	MAX = -1;
	MAX_idx = 0;
	for(int i=idx; i<=idx+x; i++)
	{
		if(i >= n)
			break;
		if(v[i]>MAX)
		{
			MAX = v[i];
			MAX_idx = i;
		}
	}
	
	if(MAX!=-1)
	{
		v.erase(v.begin() + MAX_idx);
		v.insert(v.begin() + idx, MAX);
		x -= (MAX_idx-idx);
		// cout << "front:"<<MAX<<endl;
		// cout << "minus:"<<MAX_idx-idx<<endl;
	}
	
	Exchange(idx+1);
}

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		v.push_back(tmp);
	}
	
	cin >> x;
	
	Exchange(0);
	
	for(int i=0; i<v.end()-v.begin(); i++)
		cout << v[i] <<" ";	
}
