#include <iostream>
#include <string>
#include <vector>

using namespace std;

int n, x, ans;
vector<int> v;

void Searching(int parent)
{
	bool leaf = true;
	for(int i=0; i<n; i++)
	{
		if(v[i] == parent && i!=x)
		{
			Searching(i);
			leaf = false;
		}
	}
	if(leaf && parent!=-1)
	{
		ans++;
	}
}

int main(void)
{
	int temp;
	
	cin >> n;
	for(int i=0; i<n; i++)
	{
		cin >> temp;
		v.push_back(temp); //부모를 기록
	}
	cin >> x;
	
	Searching(-1);
	
	cout << ans;
}
