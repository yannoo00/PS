#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;

typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n, m, l, r, c;
int arr[9];
int dist[100000000];
vector<pipii> edge; //<=10개. {cost, {v1, v2}}
priority_queue<pii, vector<pii>, greater<pii>> pq;
int sorted, origin;

vector<pii> v;

int main()
{
	 cin >> n;
	 for(int i=1; i<=n; i++)
	 {
	 cin >> arr[i];
	 v.push_back({arr[i], i});
	 }

	 cin >> m;
	 for(int i=0; i<m; i++)
	 {
	 cin >> l >> r >> c; //arr[l], arr[r]을 c코스트로 교체
	 edge.push_back({c, {l,r}});
	 }

	 string OG = "";
	 for(int i=1; i<=n; i++)
	 {
	 OG += to_string(i);
	 }
	 origin = stoi(OG);

	 string ANSWER=""; //정렬된 상태의 정답 값
	 sort(v.begin(), v.end());
	 for(int i=0; i<v.size(); i++)
	 {
	 ANSWER += to_string(v[i].first);
	 }

	 for(int i=1; i<100000000; i++) dist[i] = 1e9;

	 int MIN = 1e9;
	 dist[origin] = 0;
	 pq.push({0, origin});
	 while(!pq.empty())
	 {
	 int cost = pq.top().first;
	 int state = pq.top().second;
	 pq.pop();

	 string og = to_string(state);
	 string s;
	 
	 //state가 sorted와 같은지 검사하고 같으면 MIN값 갱신 시도
	 string test ="";
	 for(int i=0; i<n; i++)
	 {
	 test += to_string(arr[og[i]-'0']);
	 }
	 if(test == ANSWER)
	 {
	 MIN = min(MIN, cost);
	 }

	 for(int i=0; i<m; i++) //모든 간선을 순회하면서
	 {
	 s = og;
	 int edge_cost = edge[i].first;
	 int v1 = edge[i].second.first;
	 int v2 = edge[i].second.second;

	 char tmp = s[v1-1];
	 s[v1-1] = s[v2-1];
	 s[v2-1] = tmp;
	 int next = stoi(s);
	 
	 if(dist[next] > cost + edge_cost) //최소값이 갱신되는 경우에만 push
	 {
	 dist[next] = cost+edge_cost;
	 pq.push({dist[next], next});
	 }
	 }
	 }

	 int ans = MIN;
	 if(ans == 1e9) cout << -1;
	 else cout << ans;
}
