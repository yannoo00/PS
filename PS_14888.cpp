#include <iostream>#include <string>using namespace std;

int n;
int arr[11];
int oper[4];
int oper_set[11];
bool visited[10]{0, };// maximum blank = 10int Min = 2000000000;
int Max = -2000000000;

void PlusRecursion(int, int);
void MinusRecursion(int, int);
void MultipleRecursion(int, int);
void DivideRecursion(int, int);

int main(void)
{

	cin>>n;

	for(int i =0; i< n; i++)
		cin>>arr[i];

	cin >> oper[0] >> oper[1] >> oper[2] >> oper[3];// 0:+, 1:-, 2:*, 3: /.

	int blank = n-1;

	PlusRecursion(0, 0);
	cout << Max << "\n" << Min;

}

void PlusRecursion(int idx, int depth)
{
	if(depth == oper[0])
	{
		MinusRecursion(0,0);
		return;
	}

	for(int i = idx; i < n-1; i++)
	{
		if(visited[i])
			continue;

		visited[i]=true;
		oper_set[i] = 0;
		PlusRecursion(i+1, depth+1);
		visited[i]=false;
	}

}
void MinusRecursion(int idx, int depth)
{
	if(depth == oper[1])
	{
		MultipleRecursion(0,0);
		return;
	}

	for(int i = idx; i< n-1; i++)
	{
		if(visited[i])
			continue;

		visited[i] = true;
		oper_set[i] = 1;
		MinusRecursion(i+1, depth+1);
		visited[i] = false;
	}
}
void MultipleRecursion(int idx, int depth)
{
	if(depth == oper[2])
	{
		DivideRecursion(0,0);
		return;
	}

	for(int i =idx; i < n-1; i++)
	{
		if(visited[i])
			continue;

		visited[i] = true;
		oper_set[i] = 2;
		MultipleRecursion(i+1, depth+1);
		visited[i] = false;
	}
}

void DivideRecursion(int idx, int depth)
{
	if(depth == oper[3])
	{
		int temp=0;

		if(oper_set[0]==0)
		{
			temp = arr[0]+arr[1];
		}
		else if(oper_set[0]==1)
		{
			temp = arr[0]-arr[1];
		}
		else if(oper_set[0]==2)
		{
			temp = arr[0]*arr[1];
		}
		else if(oper_set[0]==3)
		{
			temp = arr[0]/arr[1];
		}

		for(int i = 2; i< n; i++)
		{
			if(oper_set[i-1]==0)
			{
				temp = temp+arr[i];
			}
			else if(oper_set[i-1]==1)
			{
				temp = temp-arr[i];
			}
			else if(oper_set[i-1]==2)
			{
				temp = temp*arr[i];
			}
			else if(oper_set[i-1]==3)
			{
//c++은 부호가 다른 수끼리 나누면 양수들을 나눈 몫에 음수를 취해준다.
				temp = temp / arr[i];
			}
		}

		if(temp<Min)
			Min = temp;

		if(temp> Max)
			Max =temp;

		return;
	}

	for(int i = idx; i<n-1; i++)
	{
		if(visited[i])
			continue;

		visited[i] = true;
		oper_set[i] = 3;
		DivideRecursion(i+1,depth+1);
		visited[i] = false;
	}
}
