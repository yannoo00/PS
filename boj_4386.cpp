#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

vector<pair<double, pair<int, int>>> v;

int n;
double sum;
double x, y;

double star[100][2];
double edge[100][100];
int parent[100];

int FindParent(int k)
{
	if(k == parent[k])
		return k;
	
	return parent[k] = FindParent(parent[k]);
}

double Distance(double x1, double y1, double x2, double y2)
{
	return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
}

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> x >> y;	
			
		star[i][0] = x; 
		star[i][1] = y;
		
		parent[i] = i;
	}
	
	double d;
	
	for(int i=0; i<n; i++)
	{
		for(int j=i+1; j<n; j++)
		{
			d = Distance(star[i][0], star[i][1], star[j][0], star[j][1]);
			edge[i][j] = d;
			v.push_back({ d,{i, j}});
		}
	}
	sort(v.begin(), v.end());
	
	int n1, n2;
	int p1, p2;
	
	for(int i=0; i<v.size(); i++)
	{
		n1 = v[i].second.first;
		n2 = v[i].second.second;
		p1 = FindParent(n1);
		p2 = FindParent(n2);
		
		if(p1 == p2)
			continue;
		
		else
		{
			if(p1 < p2)
			{
				parent[p2] = p1;
			}
			else
			{
				parent[p1] = p2;
			}
			
			sum += v[i].first;
		}
	}

	
	
	cout << sum;
}
