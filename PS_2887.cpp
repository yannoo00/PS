#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;

typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n;

struct Planet
{
	 int x;
	 int y;
	 int z;
};

vector<Planet> v;
vector<pipii> edge;
vector<pii> srtX;
vector<pii> srtY;
vector<pii> srtZ;
int parent[100001];

int Find(int node)
{
	 if(parent[node] == node)
	 {
	 	return node;
	 }
	 else
	 {
	 	return parent[node] = Find(parent[node]); // root 부모를 반환
	 }
}

bool Union(int node1, int node2)
{   
	 int p1 = Find(node1);
	 int p2 = Find(node2);

	 if(p1 == p2) return false; //이미 같은 집합

	 if(p1 <= p2)            //더 작은 애를 최상단 부모로
	 	parent[p2] = p1;
	 else
	 	parent[p1] = p2;

	 return true; //합치기 연산 완료
}

int main()
{
	 long long ans{0};
	 cin >> n;

	 int x, y, z;
	 Planet p;

	 for(int i=0; i<n; ++i)
	 {
		cin >> x >> y >> z;
		parent[i] = i;

		p.x = x;
		p.y = y;
		p.z = z;

		v.push_back(p);
		srtX.push_back({x, i});
		srtY.push_back({y, i});
		srtZ.push_back({z, i});
	 }
	 
	 sort(srtX.begin(), srtX.end());
	 sort(srtY.begin(), srtY.end());
	 sort(srtZ.begin(), srtZ.end());

	 for(int i=0; i<n-1; ++i)
	 {
		edge.push_back({abs(srtX[i].first - srtX[i+1].first), {srtX[i].second, srtX[i+1].second}}); //{cost, v1, v2}
		edge.push_back({abs(srtY[i].first - srtY[i+1].first), {srtY[i].second, srtY[i+1].second}});
		edge.push_back({abs(srtZ[i].first - srtZ[i+1].first), {srtZ[i].second, srtZ[i+1].second}});
	 }

	 sort(edge.begin(), edge.end()); //cost 순 정렬

	 long long   cost;
	 int         len = edge.size();
	 int         v1, v2;

	 for(int i=0; i<len; ++i)
	 {
		cost =    edge[i].first;
		v1   =    edge[i].second.first;
		v2   =    edge[i].second.second;

		if(!Union(v1, v2)) //이미 같은 집합인 경우 건너뛰기
		{
			continue;
		}

		ans += cost;
	 }

	 cout << ans;

	 return 0;
}
