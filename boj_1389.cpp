#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int v, e, v1, v2;
int edges[101][101];
bool visit[101]; //initialize each BFS end
int baconScore[101];
int MIN = 987654321;
int MINV = 0;
queue<pair<int, int>> q;

int main()
{  
	 cin >> v >> e;
	 for(int i=0; i<e; i++)
	 {
	 cin >> v1 >> v2;

	 edges[v1][v2] = 1;
	 edges[v2][v1] = 1;
	 }

	 //BFS
	 for(int i=1; i<=v; i++)
	 {
	 int startV = i;
	 int depth = 1;
	 int curV = startV;
	 visit[startV] = true;

	 q.push({startV, 1});
	 while(!q.empty())
	 {
	 curV = q.front().first;
	 depth = q.front().second;
	 q.pop();

	 for(int j=1; j<=v; j++)
	 {
	 int nextV = j;
	 if(!visit[nextV] && edges[curV][nextV])
	 {
	 visit[nextV] = true;
	 
	 baconScore[startV] += depth;
//cout<<startV<<" score += "<<depth<<endl;

	 q.push({nextV, depth+1});
	 }
	 }
	 depth++;
	 }

	 if(baconScore[startV]<MIN)
	 {
	 MIN = baconScore[startV];
	 MINV = startV;
	 }
	 for(int j=0; j <= v; j++) visit[j]=false;
	 //BFS 1 cycle end
	 }

	 //for(int i=1; i<=v; i++) cout <<i <<":" << baconScore[i]<<" | " ;

	 cout << MINV; //vertex번호를 출력

}
