#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <set>

using namespace std;

int n; // <= 5000
long long arr[5000];
long long a1, a2, a3;
long long MIN = 1e18;

vector<long long> negative;
vector<long long> positive;
vector<long long> v;

int main()
{
	 cin.tie(NULL); ios::sync_with_stdio(false);

	 cin >> n;

	 for(int i=0; i<n; i++)
	 {
	 cin >> arr[i];

	 if(arr[i]<0)
	 negative.push_back(arr[i]);
	 else
	 positive.push_back(arr[i]);
	 v.push_back(arr[i]);
	 }

	 sort(negative.begin(), negative.end());
	 sort(positive.begin(), positive.end());
	 sort(v.begin(), v.end());

	 //case 1
	 if(positive.size()>=3)
	 {
	 long long cand = positive[0]+positive[1]+positive[2];
	 if(abs(MIN) > abs(cand))
	 {
	 MIN = cand;
	 a1 = positive[0];
	 a2 = positive[1];
	 a3 = positive[2];
	 }
	 }
	 //case 2
	 int nLen = negative.size();
	 if(nLen>=3)
	 {
	 long long cand = negative[nLen-1] + negative[nLen-2] + negative[nLen-3];
	 if(abs(MIN) > abs(cand))
	 {
	 MIN = cand;
	 a1 = negative[nLen-1];
	 a2 = negative[nLen-2];
	 a3 = negative[nLen-3];
	 }
	 }

	 //case 3. 음수 하나, 양수 하나, 음수 또는 양수 하나.
	 bool isFind = false;
	 for(int i=0; i<positive.size(); i++)
	 {
	 if(isFind) break;

	 long long pos = positive[i];

	 for(int j=0; j<negative.size(); j++)
	 {
	 if(isFind) break;

	 long long neg = negative[j];
	 long long target = (pos + neg) * -1;

	 if(binary_search(v.begin(), v.end(), target) && target!=pos && target!=neg) //정확히 0을 만들 수 있는 경우. 더 이상 탐색할 필요 없음 -> target 값이 정확히 존재하는 경우.
	 {
	 a1 = pos;
	 a2 = neg;
	 a3 = target;
	 isFind = true;
	 }
	 else //0을 만들 수 없는 경우. * neg 또는 pos를 찾았다면 그 다음 수 찾아줘야 함 * {
	 //target과 같거나 더 큰 숫자 (이 경우 무조건 더 큰 값일 것)
	 int lower_idx = lower_bound(v.begin(), v.end(), target) - v.begin();
	 int lower = lower_idx -1; //lower은 타겟보다 더 작은 숫자
	 int upper = lower_idx; //uppwer은 타겟보다 더 큰 숫자

	 if(lower >= 0 && lower < v.size() && v[lower] == neg || v[lower] == pos)
	 {
	 while(lower >= 0 && v[lower] == neg || v[lower] == pos)
	 lower -= 1; //범위체크 필요
	 }
	 if(upper >= 0 && upper < v.size() && v[upper] == neg || v[upper] == pos) //target 값 이상의 값이 존재하지 않는다면 v.end()를 반환했을 것.
	 {
	 while(upper < v.size() && v[upper] == neg || v[upper] == pos)
	 upper += 1; //범위체크 필요
	 }

	 long long cand = 1e18;
	 
	 if(upper >= 0 && upper < v.size() && v[upper]!=neg && v[upper]!=pos)
	 {
	 cand = target*(-1) + v[upper];
	 if(abs(MIN) > abs(cand))
	 {
	 MIN = cand;
	 a1 = pos;
	 a2 = neg;
	 a3 = v[upper];
	 }
	 }
	 if(lower >= 0 && lower < v.size() && v[lower]!= neg && v[lower]!= pos)
	 {
	 cand = target*(-1) + v[lower];
	 if(abs(MIN) > abs(cand))
	 {
	 MIN = cand;
	 a1 = pos;
	 a2 = neg;
	 a3 = v[lower];
	 }
	 }

	 }
	 }
	 }

	 vector<long long> ans;
	 ans.push_back(a1);
	 ans.push_back(a2);
	 ans.push_back(a3);

	 sort(ans.begin(), ans.end());

	 for(int i=0; i<3; i++) cout << ans[i] <<" ";

}
