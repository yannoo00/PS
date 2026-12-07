#include <iostream>
#include <vector>
#include <algorithm>
#include <vector>
#include <map>
#include <stack>

using namespace std;

int arr[1000000];
int front[1000000];
int finder[500001];

int n;

vector<pair<int, int>> v;
map<int, int> m;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int from, to;
	
	cin >> n;
//cout<<"ndone";	
	for(int i=0; i<=500000; i++)
	{
		front[i] = i;
		finder[i] = 999999;
	}	

	for(int i=0; i<n; i++)
	{
		cin >> from >> to;
		v.push_back({from, to});
		finder[to] = from;
	}
	sort(v.begin(), v.end());	
	
	for(int i=0; i<n; i++)
	{
		arr[i] = v[i].second;
	}

	for(int i=0; i<n; i++)
	{

		auto iter = m.lower_bound(arr[i]);
		
		if(iter!=m.end() && iter->first == arr[i])
			continue;
		
		auto temp_iter = iter;
		
		if( temp_iter != m.begin() ) //맨 앞에 들어간게 아니라면
		{
			--temp_iter; 
			
			front[i] = temp_iter->second;
		}		
		
		if( iter!=m.end() ) //맨 뒤에 들어갈 수는 없는 경우
		{
			m.erase(iter); 
			m[arr[i]] = i; 
		}
		else if( iter == m.end()) //가장 큰 수여서 마지막에 들어가는 경우
			m[arr[i]] = i;
	}	
	cout << n - m.size() <<"\n";

	auto iter = --m.end();
	int k = iter->second;

	stack<int> STACK;
	while(true)
	{ 

		if(k == front[k])
		{
			STACK.push(arr[k]);
			finder[arr[k]] = 999999; //arr[k]는 LIS에 포함되는 숫자, finder에서 제거해야함
			break;
		}			
		STACK.push(arr[k]);
		finder[arr[k]] = 999999;
		k = front[k]; //front에 저장되어있는것 : index 
	}
	
	sort(finder, finder+500001);
	for(int i= 0; i<=n; i++)
	{
		if(finder[i]>500000)
			continue;
		cout << finder[i] <<"\n";	
	}
}
