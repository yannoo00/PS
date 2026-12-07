#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int v, e;
int arr[10001];
vector<pair<int, pair<int, int>>> g;

int main(void)
{
	cin >> v >> e;
	
	int a, b, c;
	
	for(int i=0; i<e; i++)
	{
		cin >> a >> b >> c;
		
		g.push_back( make_pair(c, make_pair(a, b)) );
	}

	sort(g.begin(), g.end()); //first(value) 오름차순 정렬
	
	
	int f=0, s=0, cost=0;
	int sum = g[0].first;
	arr[g[0].second.first] = 1;
	arr[g[0].second.second] = 1;
	int group = 2;	
	
	for(int i=1; i<g.size(); i++)
	{
		f = g[i].second.first;
		s = g[i].second.second;
		cost = g[i].first;
//cout<<cost<<"\n";
		
		if(arr[f]==0 && arr[s]==0)
		{
			arr[f]=group;
			arr[s]=group;
			group++;
			
			sum+=cost;
		}
		else if(arr[f] == arr[s])		
		{
			continue;
		}
		else if(arr[f]==0 && arr[s]!=0)
		{
			arr[f]=arr[s];
			sum+=cost;
		}
		else if(arr[f]!=0 && arr[s]==0)
		{
			arr[s]=arr[f];
			sum+=cost;
			//cout<<"ok: "<<cost << "&"<<arr[s];
		}
		else if(arr[f]!=0 && arr[s]!=0)
		{
			if(arr[f]<arr[s])
			{
				int temp = arr[s];
				for(int j=1; j<=v; j++)
				{
					if(arr[j] == temp)
						arr[j] = arr[f];
				}
			}
				
			else
			{
				int temp = arr[f];
				for(int j=1; j<=v; j++)
				{
					if(arr[j] == temp)
						arr[j] = arr[s];
				}				
			}
			sum+=cost;
		}
	}

	
	cout << sum;
	
}
