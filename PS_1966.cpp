#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

int size00, idx;

int main(void)
{
	int n;
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> size00 >> idx;
		queue<int> q;
		int temp;
		int arr[100]={};
		
		for(int j=0; j<size00; j++)
		{
			cin >> temp; q.push(temp);
			arr[j]=temp;
		}
		sort(arr,arr+size00, greater<int>()); //arr[0] = max
		
		int max_cnt = 0;
		int idx_cnt = 0;
		int ans = 1;
		
		while(true)
		{
			if(q.front() == arr[max_cnt])
			{
				if(idx_cnt == idx)
				{
					cout << ans <<"\n";
					break;
				}
				
				max_cnt++;
				q.pop();
				ans++;
				idx_cnt++;
			}
			
			else if(q.front() < arr[max_cnt])
			{
				if(idx_cnt == idx)
				{
					idx = q.size()-1;
					idx_cnt = -1;
				}
				
				q.push(q.front());
				q.pop();
				idx_cnt++;
			}
		}

	}
}
