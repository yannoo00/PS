#include <iostream>
#include <string>
#include <vector>

using namespace std;

long long n, m, k, tmp, a, b, c;
vector<long long> tree(1000001);
vector<long long> arr(1000001);

void Add(long long nth, long long val)
{
	while(nth <= n)
	{
		tree[nth] += val;
		nth += (nth & -nth); //이진수에서 
	}
}

long long Sum(long long nth)
{
	long long result = 0;
	while(nth>0)
	{
		result += tree[nth];
		nth &= (nth-1); //이진수에서 가장 뒤에 있는 1을 떼는 연산
	}
	return result;
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> m >> k;
	
	for(long long i=1; i<=n; i++)
	{
		cin >> tmp;	
		Add(i, tmp);
		arr[i] = tmp;
	}
	
	for(long long i=0; i<m+k; i++)
	{
		cin >> a >> b >> c;
		if(a==1)
		{
			long long factor = c - arr[b];
			long long idx = b;
			arr[b] = c;
			
			Add(idx, factor);
		}
		else if(a==2)
		{
			cout << Sum(c) - Sum(b-1) << "\n";
		}
	}
}
