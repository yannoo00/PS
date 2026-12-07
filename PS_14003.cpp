#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;

int arr[1000001];
int dp[1000001];
vector<pair<long long, long long>> arrV;
int tree[3000000];

/* 구간의 최대값을 저장하는 인덱스 트리
*/

/* l~r arr의 targetL ~ targetR 인덱스 사이에서 가장 큰 값 
*/
int getMax(int l, int r, int idx, int targetL, int  targetR)
{
	if (targetL <= l && r <= targetR)
	{
		return tree[idx]; //내가 완전히 포함되면 내 구간에서의 최대값 리턴
	}
	else if (targetR < l || r < targetL)
	{
		return 0; //내가 구간 완전히 벗어난 경우 0 리턴 
	}
	else
	{
		int MAX = 0;
		int mid = (l + r) / 2;

		return MAX = max(getMax(l, mid, idx * 2, targetL, targetR), getMax(mid + 1, r, idx * 2 + 1, targetL, targetR));
	}
}

/* target이 내 구간에 포함되면 내 값 수정하고 자식 호출 
*/
void Update(int l, int r, int idx, int target, int value)
{
	if (l == target && r == target) //target하는 index가 나.
	{
		tree[idx] = max( value, tree[idx] );
		return;
	}

	if (l <= target && target <= r) //target 인덱스가 내 구간 안에 있음 
	{
		tree[idx] = max(tree[idx], value); //나의 max 값을 수정하고 내려가 

		int mid = (l + r) / 2;

		Update(l, mid, idx * 2, target, value);
		Update(mid + 1, r, idx * 2 + 1, target, value);
	}
	else //내 범위를 벗어날 경우 나랑 상관 없음
	{
		return;
	}
}

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> n;
	arrV.push_back({ -9987654321,0 });
	
	for (int i = 1; i <= n; i++)
	{
		int tmp;
		cin >> tmp;

		arr[i] = tmp;
		arrV.push_back({tmp, -i}); // 정렬 : 1. 값 순서대로 오름차순  2. 인덱스 번호 내림차순
	}
	sort(arrV.begin(), arrV.end()); //vector에 인덱스가 음수로 들어가있음 주의

	int MAX = 0;
	// 제일 작은 값부터, 실제 index상 자신보다 작은 애들 중 가장 큰 dp값 +1 을 자신의 값으로 
	for (int i = 1; i <= n; i++)
	{
		int idx = arrV[i].second * -1; //arr[i]의 원래 인덱스 (정렬된 순서대로 작은 숫자부터 꺼내서 그 수보다 앞에있는 값들에 대한 구간 체크)

		dp[idx] = getMax(1, n, 1, 1, idx - 1) + 1; //나보다 인덱스가 작은 애들이 가진 dp값 중 제일 큰 값에 +1. 단 아직 나보다 큰 값은 계산 안헀음

		Update(1, n, 1, idx, dp[idx]); //정렬배열 idx의 최대값을 dp[idx]로 수정

		MAX = max(dp[idx], MAX);
	}

	int finding = MAX;
	int prev = 1987654321;
	vector<int> ans;

	for (int i = n; i >= 1; i--)
	{
		if (dp[i] == finding && prev > arr[i])
		{
			ans.push_back(arr[i]);

			finding--;
			prev = arr[i];
		}
	}

	cout << MAX << endl;
	for (int i = ans.size() - 1; i >= 0; i--)
	{
		cout << ans[i] << " ";
	}

}
