#include <iostream>

using namespace std;

int arr[99999];

int main(void)
{
	int n=0, m=0;
	
	cin >> n >> m;
	
	int cnt = 0;
	int uniform = 1;
	
	int v1=0, v2=0;
	
	arr[1]=1;
	
	for(int i= 0 ; i< m; i++)
	{
		
		cin >> v1 >> v2;
		
		if(arr[v1]==0 && arr[v2]==0) //둘 다 0일 때는 집합 갯수+1 
		{
			cnt++;
			uniform++;
			arr[v1] = uniform;
			arr[v2]  = uniform;
		}
		
		else
		{
			if(arr[v1]!=0 && arr[v2]!=0) // 둘 다 0이 아니고
			{
				if(arr[v1] == arr[v2]) //둘이 같을 때는 pass
					continue;
				
				if(arr[v1] < arr[v2])
				{
					cnt -- ;
					int temp = arr[v2];
					int goal = arr[v1];
					for(int j = 1; j<= n; j++)
					{
						if(arr[j] == temp)
							arr[j] = goal;
					}
				}
				else if(arr[v1] > arr[v2])
				{
					cnt --;
					int temp = arr[v1];
					int goal = arr[v2];
					for(int j =1; j<=n; j++)
					{
						if(arr[j] == temp)
							arr[j] = goal;
					}
				}
			}
			else if(arr[v1] == 0 && arr[v2]!= 0)
			{
				arr[v1] = arr[v2];
			}
			else if(arr[v1]!=0 && arr[v2]==0)
			{
				arr[v2] = arr[v1];
			}
			else
				continue;
		}
		
	}
	
	int newCount=-1;
	for(int i= 1; i<=n; i++)
	{
		if(arr[i]==1)
			newCount++;
	}
	
	
	cout << newCount;
}
