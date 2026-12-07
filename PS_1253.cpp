#include <iostream>
#include <string.h>
#include <algorithm>
#include <queue>
#include <vector>
#include <map>

using namespace std;

int n, cnt;
int tmp;
vector<int> v;
vector<int> container;
map<int, int> m; //중복 개수

int main()
{
	 cin >> n; // n <= 2000

	 for(int i=0; i<n; i++)
	 {
	 cin >> tmp;
	 v.push_back(tmp);
	 if(m.find(tmp)!=m.end())
	 m[tmp]++;
	 else
	 m[tmp] = 1;
	 }
	 int front = 0;
	 int back = n-1;

	 sort(v.begin(), v.end()); //v[i] 음수 가능
	 for(int i=0; i<n; i++)
	 {
	 for(int j=i+1; j<n; j++)
	 {
	 if(v[i] == 0 && m[v[j]]<2)
	 continue;
	 if(v[j] == 0 && m[v[i]]<2)
	 continue;

	 if(v[i] == 0 && v[j] == 0)
	 {
	 if(m[0]<3)
	 continue;
	 }
	 container.push_back(v[i] + v[j]);
	 }
	 }

	 sort(container.begin(), container.end());

	 for(int i=0; i<n; i++)
	 {
	 if(binary_search(container.begin(), container.end(), v[i]))
	 cnt++;
	 }

	 cout << cnt;
}
