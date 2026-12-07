#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>

using namespace std;

int n;

int main()
{    
	 while(true)
	 {
	 cin >> n;
	 if(cin.eof()) break;

	 int tmp = 0;
	 vector<int> v;
	 vector<int> LIS;

	 for(int i=0; i<n; i++)
	 {
	 cin >> tmp;
	 v.push_back(tmp);
	 }

	 LIS.push_back(v[0]);
	 for(int i=1; i<n; i++)
	 {
	 if(v[i] > LIS.back())
	 {
	 LIS.push_back(v[i]);
	 }
	 else
	 {
	 LIS[lower_bound(LIS.begin(), LIS.end(), v[i]) - LIS.begin()] = v[i];
	 }
	 }

	 cout << LIS.size()<<endl;
	 }
}
