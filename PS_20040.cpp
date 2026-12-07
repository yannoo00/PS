#include <iostream>
#include <algorithm>

using namespace std;

int p[500001];

int Parent(int vertex)
{
	while(p[vertex] != vertex)
		vertex = p[vertex];
		
	return p[vertex];
}

int n, m;
int s, e;
int sp, ep;

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);	
	
	cin >> n >> m;
	
	
	int ans = -1;
	int cnt = 0;
	
	for(int i=0; i<n; i++)
		p[i]=i;
	
	for(int i=0; i<m; i++)
	{
		cnt++;
		cin >> s >> e;
		
		if(ans!=-1)
			continue;
		
		sp = Parent(s);
		ep = Parent(e);
		
		if(sp == ep)
			ans = cnt;
		
		else if(sp != ep)
		{
			p[ep] = sp;
		}
	}
	
	if(ans==-1)
		cout << 0;
	else
		cout << ans;
}
