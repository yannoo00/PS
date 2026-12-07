#include <iostream>
#include <stdio.h>
#include <vector>
#include <string.h>
#include <cmath>
#include <math.h>
#include <algorithm>

#include <queue>
#include <stack>
#include <iomanip>
#include <set>

using namespace std;

typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n, m;
int r1{-1}, r2{-1}, c1{-1}, c2{-1};

int dir[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
int arr[1501][1501];



int loca_to_idx[1501][1501];
bool visited[1501][1501];

int parent[2250001];
pii idx_to_loca[2250001];

priority_queue<pipii, vector<pipii>, greater<>> pq;



int getParent(int r, int c)
{
    int node = loca_to_idx[r][c];
    int p = parent[node];
    if(p == node)
        return node;

    else
    {
        pii ploc = idx_to_loca[p];
        int pr = ploc.first;
        int pc = ploc.second;

        return parent[node] = getParent(pr, pc);
    }
}


void Union(int r1, int c1, int r2, int c2)
{
    int p1 = getParent(r1, c1);
    int p2 = getParent(r2, c2);

    if(p1 == p2) return;

    parent[p2] = p1;
}


void DFS(int r, int c)
{
    visited[r][c] = true;

    for(int i=0; i<4; ++i)
    {
        int next_r = r+dir[i][0];
        int next_c = c+dir[i][1];

        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m )
            continue;
        if(arr[next_r][next_c] == -1)
            continue;
        if(visited[next_r][next_c])
            continue;
        
        //부모 통일
        Union(r, c, next_r, next_c);
        DFS(next_r, next_c);
    }
}


bool CheckSwan()
{
    int p1 = getParent(r1, c1);
    int p2 = getParent(r2, c2);

    if(p1 == p2)
        return true;
    else
        return false;
    
}




int main(void)
{   
    cin >> n >> m;
    
    int idx = 0;
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            loca_to_idx[i][j] = idx;
            idx_to_loca[idx] = {i,j};
            parent[idx] = idx;

            idx++;
        }
    }

    string s;
    for(int i=0; i<n; ++i)
    {
        cin >> s;
        for(int j=0; j<m; ++j)
        {
            char t = s[j];
            if(t == '.') //물
            {
                pq.push({0, {i, j}});
                continue;
            }
            else if(t == 'X')
            {
                arr[i][j] = -1;
            }
            else //백조 위치
            {
                pq.push({0, {i, j}});
                
                if(r1!=-1)
                {
                    r2 = i;
                    c2 = j;
                }
                else
                {
                    r1 = i;
                    c1 = j;
                }
            }
        }
    }


    /*
    초기 물인 곳을 모두 검사한다. (0번째에 만나는 경우 탐지)
    */
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<m; ++j)
        {
            if(!visited[i][j] && !arr[i][j])
            {
                DFS(i, j);
            }
        }
    }
    if(CheckSwan())
    {
        //cout <<"end!";
        cout << 0 ;
        return 0;
    }


    //이제부턴 얼음을 녹여야 연결 가능하다
    memset(visited, 0, sizeof(visited));
    int prev_depth = 0;
    while(!pq.empty())
    {
        int depth = pq.top().first;
        int r = pq.top().second.first;
        int c = pq.top().second.second;
        pq.pop();

        if(visited[r][c]) continue;
        visited[r][c] = true;

//cout << "depth:"<<depth <<", {r,c}= "<<r << "," << c <<endl;

        if(depth != prev_depth)
        {
            int p1 = getParent(r1, c1);
            int p2 = getParent(r2, c2);

            if(p1 == p2)
            {
                cout << prev_depth;
                return 0;
            }
            
            prev_depth++;
        }

        for(int i=0; i<4; ++i)
        {
            int next_r = r + dir[i][0];
            int next_c = c + dir[i][1];
            if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= m) continue;

            // 물 또는 백조 만남
            // 또는 이미 녹은 빙판.
            // push는 필요 없고 부모 통일
            //닿은 적 없는 빙판
            if(arr[next_r][next_c] == -1)
            {
                //cout << "Melting iceberg\n";
                arr[next_r][next_c] = depth+1; //depth+1 이 되어야 녹는다.
                pq.push({depth+1, {next_r, next_c}});
            }
            
            else if(arr[next_r][next_c] == 0 || arr[next_r][next_c] <= depth)
            {
                Union(r, c, next_r, next_c);
            }
        }
    }

    //cout << "queue is empty ";
    cout << prev_depth;
    return 0;
}
