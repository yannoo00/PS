#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

vector<int> prime;
int cnt;
int k, n;

priority_queue<int, vector<int>, greater<int>> pq; //오름차순

int main()
{
	cin >> k >> n;

	for (int i = 0; i < k; i++)
	{
		int tmp;
		cin >> tmp;

		prime.push_back(tmp);
		pq.push(tmp);
	}

	int prev = 0; //이전에 꺼낸 소수
	for (int i=0; i < 10*n; i++)
	{
		int front = pq.top(); //가장 작은 소수를 pop
		pq.pop();

		if (prev == front) 
			continue; //pop한 값이 중복값이라면 다시 push 안함. 모든 수가 소수이므로 같은 값을 다른 조합으로 만들 수가 없다.
		prev = front;

		cnt++; //꺼낸 횟수 ++		
		if (cnt == n) //n번째 pop했다면 
		{
			cout << front; 
			break;
		}

		for (int j = 0; j < k; j++)
		{
			long long next = front * prime[j];
			if(next > INT_MAX) 
				continue;
			else
				pq.push(next);
		}
	}
}
