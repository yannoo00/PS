#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

int n, k;
int dif;

queue <int> q;
bool visited[400001];

int level;

int main(void)
{
	cin >> n >> k;
	
	dif = k-n;

	if(dif == 0)
	{
		cout<<0;
		return 0;
	}
	
	else if(dif<0)
	{
		cout << dif*-1;
		return 0;
	}
	
	else if(dif>0)
	{
		q.push(n);
		
		while(!q.empty())
		{	
			int len = q.size();
			
			for(int i=0; i<len; i++)
			{
//visited[q.front()] == true;
				
				if(q.front()==k)
				{
					cout << level;
					return 0;
				}
				else
				{
					if(!visited[q.front()+1] && q.front()+1 <= 100000)
					{
						q.push(q.front()+1);
						visited[q.back()]=1;
					}
						

					if(!visited[q.front()-1] && q.front()-1 >= 0)
					{
						q.push(q.front()-1);
						visited[q.back()]=1;
					}
						

					if(!visited[q.front()*2] && q.front()*2 <= 200000)
					{
						q.push(q.front()*2);
						visited[q.back()]=1;
					}
						

					q.pop();
				}		
			}
			
			level++;
		}
	}
}
