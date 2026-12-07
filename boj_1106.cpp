#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>

using namespace std;

int c, n;
int dp[1001][21];
int lowest[1001];

vector<pair<int, int>> cities;

int main()
{    
	 cin >> c >> n; //c<=1000, n<=20

	 int cost, value;//
	 for(int i=0; i<n; i++)
	 {
	 cin >> cost >> value;
	 cities.push_back({cost, value});
	 }
	 
	 for( int i=1; i<1001; i++)
	 lowest[i] = 987654321;

	 for(int i=1; i<=c; i++)
	 {
	 for(int j=0; j<n; j++)
	 {
	 int city_c = cities[j].first;
	 int city_v = cities[j].second;

	 int cur_c = 987654321;

	 if(i >= city_v)
	 {
	 cur_c = lowest[i - city_v] + city_c;
	 }
	 else
	 {
	 cur_c = city_c;
	 }

	 if(cur_c < lowest[i])
	 {
	 lowest[i] = cur_c;
	 }
	 
	 }
	 }

	 cout << lowest[c];
}
