#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m, MAX;
vector<int> trees;
int cand;

void BinarySearch(int h, int l)
{
	if (h <= l) return;

	int mid = (h + l) / 2;
	
	long long sum{ 0 };
	for (int i = 0; i < n; i++)
	{
		int tall = trees[i];
		if (tall > mid)
		{
			sum += tall-mid;
		}
	}

	if (sum < m) //합이 m보다 작으므로 나무를 더 잘라야함 -> 높이가 낮아져야 함 
	{
		BinarySearch(mid, l);
	}
	else if (sum > m)
	{
		cand = mid;
		BinarySearch(h, mid+1);
	}
	else if (sum == m)
	{
		cand = mid;
		return;
	}
}

int main()
{
	cin >> n >> m;

	for (int i = 0; i < n; i++)
	{
		int tmp; cin >> tmp;
		trees.push_back(tmp);

		if (tmp > MAX)
			MAX = tmp;
	}

	BinarySearch(MAX, 0);

	cout << cand;

}
