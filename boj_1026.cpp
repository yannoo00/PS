#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

int n;
int a[50];
int b[50];

int main()
{
	 cin >> n;
	 for(int i=0; i<n; ++i)
	 {
	 cin >> a[i];
	 }
	 for(int i=0; i<n; ++i)
	 {
	 cin >> b[i];
	 b[i] *= -1;
	 }
	 sort(a, a+n);
	 sort(b, b+n);

	 long long ans {0};
	 for(int i=0; i<n; ++i)
	 {
	 ans += a[i] * -b[i];
	 }

	 cout << ans;
	 return 0;
}
