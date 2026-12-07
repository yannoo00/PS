#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <set>
#include <unordered_map>

using namespace std;
typedef pair<int, int> pii;

int n, val; // <= 100
int MIN {987654321};
int arr[101][101];

bool visit[101][101];

int dir[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};

set<pii> edges;
vector<pii> edgesVec[10001];



void Recursion(int r, int c)
{
    visit[r][c] = true;   
    arr[r][c] = val;
    
    for(int i=0; i<4; ++i)
    {
        int next_r = r+dir[i][0];
        int next_c = c+dir[i][1];

        if(next_r < 0 || next_r >= n || next_c < 0 || next_c >= n) continue;
        if(visit[next_r][next_c]) continue;
        if(!arr[next_r][next_c])
        {
            edges.insert({r, c});
            continue;
        } 

        Recursion(next_r, next_c);
    }
}



int main(void)
{
    cin >> n;
    cin.ignore();

    for(int i=0; i<n; ++i)
    {
        for( int j=0; j<n; ++j )
        {
            cin >> arr[i][j];
        }
    }


    //대륙 번호 표시
    val = 1;
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<n; ++j)
        {
            if(!visit[i][j] && arr[i][j])
            {
                Recursion(i, j);
                val ++;
            }
        }
    }

    //set의 좌표 vector에 대륙별로 넣어주기 
    for( auto iter : edges )
    {
        int r = iter.first;
        int c = iter.second;
        int continent = arr[r][c];

        edgesVec[continent].push_back({r, c});
    }

        //내 대륙 edge가 아닌 다른 대륙 edge들이랑 길이 검사
        //중간에 다른 육지가 있다 -> 내 대륙이면 그 대륙이 다른 대륙이랑 검사할거고,
        //                        내 대륙이 아니라면 내가 그 대륙이랑 만날거고.

    //모든 대륙의 edge에 대해 순회
    for(int i=1; i<=val; ++i)
    {
        int len = edgesVec[i].size();
        for(int j=0; j<len; ++j)
        {
            int r = edgesVec[i][j].first;
            int c = edgesVec[i][j].second;

            for(int k=i+1; k<=val; ++k)
            {
                int innerLen = edgesVec[k].size();
                for(int l=0; l<innerLen; ++l)
                {
                    int next_r = edgesVec[k][l].first;
                    int next_c = edgesVec[k][l].second;

                    int diff = abs(r-next_r) + abs(c-next_c);

                    if(diff < MIN) MIN = diff;
                }
            }
        }
    }

    
    cout << MIN-1;

    return 0;
}
