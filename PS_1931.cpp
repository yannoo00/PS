#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

//끝나는 시간 오름차순으로 정렬, dp[i]는 시작시간보다 끝나는 시간이 작은 i-1 이하를 탐색하여 가장 큰 수에 +1한 값을 취함.
vector <pair<int, int>> v;
int dp[100001];
int MAX = 1;

bool compare(const pair<int, int>a, const pair<int, int>b)
{
	if(a.second == b.second)
		return a.first < b.first;
	
	else
		return a.second < b.second;
	
}

int main(void)
{ 
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	
	int n;
	cin >> n;
	
	int start, end;
	
	for(int i=0; i<n; i++)
	{
		cin >> start >> end;
		
		v.emplace_back(make_pair(start,end));
	}
	
	sort(v.begin(), v.end(), compare)  ;
	
	//for(int i=0; i<n; i++)
	//{
	//	cout<< "first, second"<<v[i].first<<" "<<v[i].second<<"\n";
	//}
	
	dp[0] = 1;
	
	int temp;
	
	for(int i=1; i<n; i++)
	{
		temp = upper_bound(v.begin(), v.begin()+i, make_pair(2147483647, v[i].first), compare)-v.begin();
		
//cout<<"temp : "<<temp<<"\n";
		
		if(v[temp].second==v[i].first) //'초과'하는 값을 발견하지 못해서 last를 반환함. 이 때 last, first가 같다면 사용가능
		{
			dp[i] = max(MAX, dp[temp-1]+1);
//cout<<"checked1\n";
		}
		
		else if(temp-1 < 0)
		{
			dp[i] = MAX;
			
//cout<<"checked2\n";
		}
		
		else if(v[temp-1].second <= v[i].first) //초과하는 값의 인덱스 찾아 반환했고 그 바로 앞 값이 같거나 더 작을 때
		{
			dp[i] = max(MAX, dp[temp-1]+1);
			
//cout<<"checked3\n";
		}
		
		else
		{
			dp[i] = MAX;
//cout<<"checked4\n";
		}

		
		if(dp[i]>MAX)
			MAX = dp[i];
	}
	
	//for(int i=0;i <n;i ++)
	//	cout<<dp[i]<<" ";
	//cout<<"\n";
	
	cout << dp[n-1];
	
}
