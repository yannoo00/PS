#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, m;
vector<int> party[51];
vector<int> people[51];
bool known[51];
bool truth_party[51];
queue<int> known_q;

int main()
{  
	 cin >> n >> m;
	 int pioneer;
	 cin >> pioneer;
	 for(int i=0; i<pioneer; i++)
	 {
	 int temp; cin >> temp;
	 known[temp] = true;
	 known_q.push(temp);
	 }

	 for(int i=1; i<=m; i++)
	 {
	 int temp; cin >> temp;
	 for(int j=0; j<temp; j++)
	 {
	 int participant; cin >> participant;
	 party[i].push_back(participant);
	 people[participant].push_back(i);
	 }
	 }

	 while(!known_q.empty())
	 {
	 int cur = known_q.front();
	 known_q.pop();

	 for(int i=0; i<people[cur].size(); i++)
	 {
	 int cur_party = people[cur][i];
	 if(truth_party[cur_party]) continue;

	 truth_party[cur_party] = true;

	 for(int j=0; j<party[cur_party].size(); j++)
	 {
	 int cur_participant = party[cur_party][j];
	 if(known[cur_participant]) continue;

	 known[cur_participant] = true;
	 known_q.push(cur_participant);
	 }

	 }
	 }

	 int ans = m;
	 for(int i=1; i<=m; i++)
	 {
	 ans -= truth_party[i];
	 }
	 cout << ans;
}
