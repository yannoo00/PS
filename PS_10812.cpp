#include <iostream>

using namespace std;

int arr[101];

int main(int argc, char* argv[])
{
	int n, m;
	cin >> n >> m;
	
	for(int i=1; i<=n; i++)
		arr[i]=i;
	
	int a,b,c;
	for(int i=0;i<m;i++)
	{
		cin >> a >> b >> c;
		
		int temp1[100]={};
		for(int j =0; j< b-c+1; j++)
		{
			temp1[j] = arr[j+c];
		}
		int temp2[100]={};
		for(int j =0; j<c-a; j++)
		{
			temp2[j] = arr[j+a];
		}
		
		int k = 0;
		for(int j = c-a-1; j>=0; j--)
		{
			arr[b-k] = temp2[j];
			k++;
		}
		
		for(int j=0; j<b-c+1; j++)
		{
			arr[a+j] = temp1[j];
		}
	}
	
	for(int i=1;i<=n;i++)
		cout<<arr[i]<<" ";
	
}
