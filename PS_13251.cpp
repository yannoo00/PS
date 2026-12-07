#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

double n, m, k, answer;
int arr[50];

int main()
{
	cin >> m;
	for(int i=0; i<m; i++)
	{
		cin >> arr[i]; //한 색상당 조약돌 개수
		n += arr[i];
	}
	cin >> k; //전체 조약돌 중 k개를 뽑을 때 k개 조약돌의 색이 모두 같을 확률
	if(k > 50) //같은 색의 조약돌이 최대 50개 뿐임 
	{
		cout << 0;
		return 0;
	}

	//각 색을 뽑는 경우의 수 하나씩 더하기

	for(int i=0; i<m; i++)
	{
		if(k > arr[i]) continue;

		double pickColor = arr[i]/n;
		for(double j=1; j<k; j++)
		{
			pickColor *= (arr[i] - j) / (n - j);
		}
		answer += pickColor;
	}

	cout<<fixed;
	cout.precision(10);
	cout << answer;
}
