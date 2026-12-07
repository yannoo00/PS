#include <iostream>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

long long n, r;

int main()
{  
	 cin >> n >> r;
	 //n종류의 젓가락(개수는 무한) 중 무작위로 뽑아서 r개 맞추기

	 cout << r*2 + n -1;
}
