#include <iostream>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, m, k;

int main()
{  
	 cin >> n >> m >> k;

	 if(k >= n+m-1)
	 {
	 cout << "YES\n";
	 for(int i=0; i<n; i++)
	 {
	 for(int j=1; j<=m; j++)
	 {
	 cout << i+j <<" ";
	 }
	 cout << "\n";
	 }
	 }
	 else
	 cout << "NO\n";
}
