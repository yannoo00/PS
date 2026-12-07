#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

struct Vector2
{
	 double x, y;

	 Vector2(int _x, int _y)
	 {
	 x = _x;
	 y = _y;
	 }

	 double cross(const Vector2& rhs) const
	 {
	 return x *rhs.y - y *rhs.x;
	 }

	 Vector2 operator - (const Vector2& rhs) const
	 {
	 return Vector2(x -rhs.x, y -rhs.y);
	 }

	 bool operator < (const Vector2& rhs) const
	 {
	 return x != rhs.x ? x < rhs.x : y < rhs.y;
	 }
};

double ccw(Vector2 a, Vector2 b)
{
	 return a.cross(b);
}
double ccw(Vector2 p, Vector2 a, Vector2 b)
{
	 return ccw(a-p, b-p);
}

bool Intersection(Vector2 a, Vector2 b, Vector2 c, Vector2 d)
{
	 //두 선분이 교차한다면 ab, cd 모두 음수일 것
	 double ab = ccw(a, b, c) * ccw(a, b, d);
	 double cd = ccw(c, d, a) * ccw(c, d, b);
	 
	 //두 선분이 한 직선 상에 있거나 끝점이 겹치는 경우
	 if(ab == 0 && cd == 0)
	 {
	 if(b<a) swap(a,b);
	 if(d<c) swap(c,d);
	 return !(b<c || d<a);
	 }

	 return ab <= 0 && cd <= 0;
}

int parent[3001];
int ans[3001];

int Find(int node)
{
	 if(parent[node] == node)
	 return node;
	 else
	 return parent[node] = Find(parent[node]);
}

void Union(int node1, int node2)
{
	 int p1 = Find(node1);
	 int p2 = Find(node2);

	 if(p1<p2)
	 parent[p2] = p1;
	 else
	 parent[p1] = p2;
}

int n;
typedef pair<int, int> pii;
vector<pair<pii, pii>> lines;

int main(void)
{   
	 cin >> n;
	 int x1, y1, x2, y2;
	 lines.push_back({{0,0},{0,0}});

	 for(int i=1; i<=n; ++i)
	 {
	 cin >> x1 >> y1 >> x2 >> y2;
	 lines.push_back({{x1, y1}, {x2, y2}});
	 parent[i] = i;
	 }

	 for(int i=1; i<=n; ++i)
	 {
	 x1 = lines[i].first.first;
	 y1 = lines[i].first.second;
	 x2 = lines[i].second.first;
	 y2 = lines[i].second.second;

	 //선분 i의 벡터
	 Vector2 a(x1, y1);
	 Vector2 b(x2, y2);

	 for(int j=i+1; j<=n; ++j)
	 {
	 x1 = lines[j].first.first;
	 y1 = lines[j].first.second;
	 x2 = lines[j].second.first;
	 y2 = lines[j].second.second;
	 
	 //선분 j의 벡터
	 Vector2 c(x1, y1);
	 Vector2 d(x2, y2);

	 if(Intersection(a, b, c, d)) //두 선분이 만난다면
	 {
	 Union(i ,j); //한 그룹으로 만들어주기
	 }
	 }
	 }

	 for(int i=1; i<=n; ++i)
	 {
	 parent[i] = Find(i);
	 ans[parent[i]]++; //ans[i] = i를 부모로 가지는 자식의 수
	 }

	 int MAX = 0;
	 int cnt = 0;
	 for(int i=1; i<=n; ++i)
	 {
	 if(ans[i]>0)
	 {
	 cnt++;
	 if(ans[i]>MAX) MAX = ans[i];
	 }
	 }
	 cout << cnt << "\n" << MAX ;
}
