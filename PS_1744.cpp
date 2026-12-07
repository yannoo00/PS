#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

int n, sum;

vector<int> positive;
vector<int> negative;



int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i=0; i<n; ++i)
    {
        int tmp;
        cin >> tmp;

        if(tmp > 0) positive.push_back(tmp);
        else negative.push_back(-tmp);
    }

    /*
    두 수를 묶거나 묶지 않거나 
    한 수에 대해서 묶을 수를 고려하는 경우 50개 
    모든 요소에 대해 묶거나 말거나를 결정할 수 있음 
    하나를 묶으려면 다른 어떤 수를 골라야하므로
    25개에 대해서만 묶는다고 생각하면 2^25 -> impossible

    반드시 곱하는게 이득인 경우: 양수*양수 => 큰 수 끼리 곱할수록 좋음
                            음수 * 음수 => 양수로 만들어야함
                            음수 * 0
    안곱하는게 이득인 경우 : 음수 * 양수 => 이건 하면 안됨 || 양수 * 0 

    0은 음수와 같이 처리하면 될 듯 하다 -> 음수끼린 곱하고 음수양수는 곱하지말고. 
    큰 수부터 먼저 곱하면 된다. 음수끼리는 작은 애부터 먼저 곱하고.
    */

    int len {0};
    len = positive.size();
    sort(positive.begin(), positive.end());
    while(!positive.empty())
    {
        int cur = positive.back();
        positive.pop_back();
        
        if(positive.empty())
        {
            sum += cur; 
            break;
        }

        int next = positive.back();
        positive.pop_back();

        if(next == 1 || cur == 1)
        {
            sum += (cur + next);
            continue;
        }

        sum += (cur * next);
    }

    len = negative.size();
    sort(negative.begin(), negative.end()); 
    while(!negative.empty())
    {
        int cur = -negative.back();
        negative.pop_back();

        if(negative.empty())
        {
            sum+=cur;
            break;
        }

        int next = -negative.back();
        negative.pop_back();

        sum += (cur * next);
    }

    cout << sum; 


    return 0;
}
