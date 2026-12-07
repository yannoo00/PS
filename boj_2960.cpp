#include <iostream>
#include <vector>

using namespace std;

int n, k;

bool primeChecker[1001];

int main()
{
	cin >> n >> k; //k번째로 지워지는 수 찾기
	int cnt = 0;

	for (int i = 2; i <= n; i++)
	{
		if (!primeChecker[i]) //안지워졌으면
		{	
			for (int j = 1; i*j <= n; j++) //배수 지우기
			{
				if (primeChecker[i*j]) continue;
				primeChecker[i*j] = true; //지웠음
				cnt++;
				if (cnt == k)
				{
					cout << i * j << endl;
				}
			}
		}
	}

}
