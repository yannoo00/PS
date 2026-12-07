#include  <iostream>
#include <vector>
#include <queue>

using namespace std;

int n;

priority_queue<int, vector<int>, greater<int>> min_heap; //앞
priority_queue<int> max_heap; //뒤 

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> n;

	int min_size = 0;
	int max_size = 0;

	int tmp = 0;
	cin >> tmp;

	int avg = tmp; //최초 입력이 평균이 되고, min힙에 들어가서 front에 오게 된다.
	min_heap.push(avg);
	min_size++;
	cout << avg << endl; //최초 평균 출력

	//최소힙이 뒤에 오는거. 뒤에 있는 front를 avg로 설정했음.
	for (int i = 1; i < n; i++)
	{
		cin >> tmp;

		if(tmp < avg)
		{
			max_heap.push(tmp);
			max_size++;
		}
		else
		{
			min_heap.push(tmp);
			min_size++;
		}

		if (min_size > max_size+2) //max_size랑 3개 차이나면 하나 옮겨줘야함
		{
			int transfer = min_heap.top(); //3 이상 차이나면
			max_heap.push(transfer); 
			max_size++;

			min_heap.pop(); 
			min_size--;
		}
		else if(min_size == max_size)
		{
			int transfer = max_heap.top();
			min_heap.push(transfer);
			min_size++;

			max_heap.pop();
			max_size--;
		}

		avg = min_heap.top(); //min힙에서 가장 작은 수가 언제나 avg
		cout <<  avg << "\n";

	}
}
