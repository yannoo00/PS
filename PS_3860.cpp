#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int n, w, h, g, x, y, e, x1, y11, x2, y2, t;
int arr[30][30];
int dist[30][30]; 
bool visit[30][30];
int dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

vector<pair<int, pair<pair<int, int>, pair<int, int>>>> edges;

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	while(true)
	{
		cin >> w >> h; // 가로 x 세로
		if(w == 0 && h== 0) break;

		//초기화 start
		//put some initializing codes here
		edges.clear();
		for(int i=0; i<30; i++)
			for(int j=0; j<30; j++)
			{
				dist[i][j] = 1987654321;
				visit[i][j] = false;
			}
				
		//초기화 end

		for(int i=0; i<h; i++)
		{
			for(int j=0; j<w; j++)
			{
				arr[i][j] = 1; //1은 잔디. 자유롭게 다닐 수 있음 
			}
		}

		cin >> g; //묘비 개수
		for(int i=0; i<g; i++)
		{
			cin >> x >> y; //묘비
			arr[y][x] = -1; // -1은 묘비 (x는 가로, y는 세로) -> 방문했을 때 정점 값이 -1 이면 return
		}

		cin >> e; //귀신 구멍 개수 
		for(int i=0; i<e; i++)
		{
			cin >> x1 >> y11 >> x2 >> y2 >> t;
			arr[y11][x1] = 2; //2는 귀신 구멍 
			edges.push_back({t, {{y11, x1}, {y2, x2}}}); //다른 곳으로 가는 간선 바로 추가
		}

		for(int i=0; i<h; i++) //y
		{
			for(int j=0; j<w; j++) //x
			{
				if(arr[i][j]== 2 || (i == h-1 && j == w -1)) continue; //유령 구멍이나 도착점에서는 간선이 나오면 안돼

				for(int k=0; k<4; k++) //상하좌우 4칸으로 가능한 edge push 
				{
					int next_x = j+dir[k][0];
					int next_y = i+dir[k][1];

					if(next_x<0 || next_x>=w || next_y<0 || next_y>=h) continue; //범위 벗어난 경우 건너뛰기
					if(arr[next_y][next_x] == -1) continue; //묘비면 건너뛰기 

					edges.push_back({1, {{i, j}, {next_y, next_x}}}); // (y, x) -> (ny, nx)로 이동하는 비용
				}

			}
		}

		//이제 0,0 에서 h-1 w-1 까지의 최단경로 구하면 됨
		//벨만 포드로 완화하면서 찾으면 될 것 같은데. 최단 경로는 반드시 simple path라는 가정 하에 n-1번 반복해서 모든 간선에 대해 검사. 81만번 * 900개 = 810,000,000 8억 1천만 번 
		//대충 계산해봤을 때 간선이 정점보다 2배 이상 많을 수는 없을 것 같다. 구조상.

		dist[0][0] = 0; //시작점은 비용 0
		bool loop = false;
		n = (w*h) - g;
		for(int i=0; i < n; i++) //(정점-1)번 반복 -> 최대 900개 노드
		{
			for(int j=0; j < edges.size(); j++) //노드가 전부 일반 잔디이고 900개인 경우, 한 정점에 2개의 간선이라고 해도 1800개. 이 반복문에서 시간 초과가 발생할 수 없음
			{				
				int cost = edges[j].first; //이동 비용
				int cur_y = edges[j].second.first.first;
				int cur_x = edges[j].second.first.second;
				int next_y = edges[j].second.second.first;
				int next_x = edges[j].second.second.second;
//cout << i << "-edge:" << j <<"th, cost:"<<cost << " y1:"<<cur_y<<" x1:"<<cur_x << " y2:"<<next_y<<" x2:"<<next_x << endl;

				if(dist[cur_y][cur_x] == 1987654321) continue;

				if(dist[cur_y][cur_x] + cost < dist[next_y][next_x]) //값의 갱신 발생
				{
					dist[next_y][next_x] = dist[cur_y][cur_x] + cost;
					if(i == n-1)
						loop = true;
				}
			}
		}

//cout << dist[2][0] <<"," << dist[1][1] << endl;
		if(loop)
			cout << "Never\n";
		//도착지점이 갱신되지 않은 경우 = 방문 불가능
		else if(!loop && dist[h-1][w-1] == 1987654321)
		{
			cout << "Impossible\n";
		}
		else if(!loop)
		{
			cout << dist[h-1][w-1] <<"\n";
		}

	}
}
