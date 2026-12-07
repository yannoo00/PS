#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int test;
bool isPrime[1000001];
vector<int> oddPrime;

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);
	//100만까지의 소수 구하기
	for (int i = 0; i < 1000001; i++)
		isPrime[i] = true;

	for (long long i = 2; i <= 1000000; i++)
	{
		if (isPrime[i]) //아직 안지워졌으면 
		{
			if (i % 2 == 1) oddPrime.push_back(i); //홀수라면 push해두고 
		
			for (long long j = i*i; j <= 1000000; j+= i)
			{
				if (isPrime[j])
				{
					isPrime[j] = false;
				}
			}
		}
	}

	while (true) 
	{
		cin >> test; 
		if (!test) return 0;

		for (int i = 0; i < oddPrime.size(); i++) //oddPrime에는 오름차순으로 소수 정렬되어있음(8만개)
		{
			int diff = test - oddPrime[i]; //이 숫자를 포함해서 test를 만들 수 있는지 확인
			if (diff < 2) break; //뒤 숫자 확인해봤자 더 작은 값

			if (isPrime[diff])
			{
				cout << test << " = " << oddPrime[i] << " + " << diff <<"\n";
				break;
			}
		}
	}
	
	
}
