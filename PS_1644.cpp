#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long n; //max 4,000,000
int arr[4000001];

vector<long long> prime;

int main()
{
	cin >> n;

	//소수 모으기
	for (long long i = 2; i <= 4000000; i++) 
	{
		if (arr[i] == 0) //i가 소수일 때 
		{
			prime.push_back(i);   //소수 모음에 푸시 

			for (long long j =i*i;  j <=4000000; j+=i)   //찾은 소수의 배수는 다 1로 
			{
				arr[j] = 1;
			}
		}
	}

	 int psize = prime.size();

	 //prime으로 구간합 구하기
	 //two ptr
	 int l = 0;
	 int r = 0;
	 int ans = 0;
	 long long cand = prime[0];
	 while(l<=r && r < psize)
	 {
	 if(cand < n)
	 {
	 cand += prime[++r];
	 }
	 else if(cand == n)
	 {
	 ans++;
	 //더 더해봤자 반드시 더 커진다
	 cand -= prime[l++];
	 }
	 else if(cand > n)
	 {
	 cand -= prime[l++];
	 }
	 }
	 cout << ans;
}
