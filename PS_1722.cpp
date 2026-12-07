#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

long long n, k, type, ans;
vector<long long> target;
vector<long long> target_seq;
long long factorial[20];

long long facto(long long i)
{
	if(i == 1 || i == 0) return 1;
	if(factorial[i]!=0) return factorial[i];

	return factorial[i] = facto(i-1) * i;
}

int main()
{
	cin >> n >> type;

	if(type == 1)
	{
		for(int i=1; i<=n; i++)
			target.push_back(i);
		cin >> k; //20!은 약 10^18*2. long long MAX는 약 10^18*9.
		//k째 수열 찾기
		long long cand;
		for(int i=1; i<=n; i++)
		{
			sort(target.begin(), target.end());
			//경우의 수와 k 비교
			for(int j=1; j<=n; j++)
			{
				if( k <= j*facto((n-i)) )
				{
					cand = target[j-1]; //j번째 수로 선택
					target[j-1] = 999999; //뒤로 밀어서 선택되지 않게

					k -= (j-1)*facto((n-i));
					break;
				}
			}
			
			cout << cand << " ";
		}

	}
	if(type == 2)
	{
		for(int i=0; i<n; i++)
		{
			long long tmp;
			cin >> tmp;
			target.push_back(tmp);
			target_seq.push_back(tmp);
			//이 숫자가 몇 번째 숫자인지 판단해서 더하기
			//ans += facto(n-1-i) * (target[i]-1);
		}
		
		for(int i=0; i<n; i++)
		{
			sort(target_seq.begin(), target_seq.end());
			long long tmp = target[i];
			int seq;
			for(int j=0; j<n; j++) //현재 target[i] 의 순서 구하기 
			{
				if(tmp == target_seq[j])
				{
					seq = j+1;
					target_seq[j] = 999999;
					break;
				}
			}
			
			//seq 번째 숫자라면
			k += facto(n-i-1) * (seq-1);
		}

		cout << k+1;
	}

}
