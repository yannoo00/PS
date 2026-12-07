#include <iostream>
#include <vector>
#include <string>
#include<stack>

using namespace std;

int n;
string input;
vector<string> program;
stack<long long> gostack;

//NUM X, POP, INV, DUP, SWP, ADD, SUB, MUL, DIV, MOD

int main()
{

	while (true)
	{
		cin >> input;

		if (input == "QUIT")
		{
			return 0;
		}
		
		else if (input == "END")
		{
			cin >> n;

			for (int test = 0; test < n; test++) //한 프로그램에 대한 검사
			{
				long long tmp{ 0 };
				bool  isError = false;
				cin >> tmp;
				gostack.push(tmp);

				for (int i = 0; i < program.size(); i++)
				{
					string cmd = program[i];
					if (cmd == "NUM")
					{
						long long num = stoi(program[i + 1]);
						i++;
						gostack.push(num);
					}
					else if (gostack.empty())
					{
						isError = true;
						break;
					}
					else if (cmd == "POP")
					{
						gostack.pop(); //그냥 팝 
					}
					else if (cmd == "INV")
					{
						long long tmp = gostack.top();
						tmp *= -1; 
						gostack.pop(); //탑 빼고 부호 바꿔서 푸시
						gostack.push(tmp);
					}
					else if (cmd == "DUP") 
					{
						long long tmp = gostack.top(); //탑 복사 후 푸시
						gostack.push(tmp);
					}

					//두 개 필요한 연산
					else if (gostack.size() < 2)
					{
						isError = true;
						break;
					}

					else if (cmd == "SWP")
					{
						long long first = gostack.top();
						gostack.pop();
						long long sec = gostack.top();
						gostack.pop();

						gostack.push(first);
						gostack.push(sec);
					}

					else if (cmd == "ADD")
					{
						long long first = gostack.top();
						gostack.pop();
						long long sec = gostack.top();
						gostack.pop();

						long long add = first + sec;
						if (abs(add) > 1000000000)
						{
							isError = true;
							break;
						}
						gostack.push(add);
					}

					else if (cmd == "SUB")
					{
						long long first = gostack.top(); //첫 번째 숫자 
						gostack.pop();
						long long sec = gostack.top(); //두 번째 숫자
						gostack.pop();

						long long sub = sec - first; //SUB: 첫 번째 숫자와 두 번째 숫자를 뺀다. (두 번째 - 첫 번째)
						if (abs(sub) > 1000000000)
						{
							isError = true;
							break;
						}
						gostack.push(sub);
					}

					else if (cmd == "MUL") // INT_MAX 초과 이슈
					{
						long long first = gostack.top();
						gostack.pop();
						long long sec = gostack.top();
						gostack.pop();

						long long mul = first * sec;
						if (abs(mul) > 1000000000)
						{
							isError = true;
							break;
						}
						gostack.push(mul);//곱해서 푸시
					}

					else if (cmd == "DIV")
					{
						long long first = gostack.top();
						gostack.pop();
						long long sec = gostack.top();
						gostack.pop();

						if (first == 0)
						{
							isError = true;
							break;
						}
					
						long long div = sec / first;
						if (abs(div) > 1000000000)
						{
							isError = true;
							break;
						}
	 gostack.push(div); //나눠서 푸시
					}

					else if (cmd == "MOD")
					{
						long long first = gostack.top();
						gostack.pop();
						long long sec = gostack.top();
						gostack.pop();

						if (first == 0)
						{
							isError = true;
							break;
						}

						long long mod = sec % first;

						if (abs(mod) > 1000000000)
						{
							isError = true;
							break;
						}
						gostack.push(mod);
					}

				}//명령어 for문

				long long ans{ 0 };
								
				//고스택 비우기 (비우면서 조건 검사)

				if (gostack.empty()) isError = true; //하나 빼기 전에 이미 비어있으면 에러
				else 
				{
					ans = gostack.top();
					gostack.pop();
				}

				if (!gostack.empty()) //하나 뺐는데 남아있으면 에러
				{
					isError = true;
					while (!gostack.empty()) gostack.pop(); //다 비워주기
				}

				if (isError) cout << "ERROR" << endl; 
				else cout << ans << endl;

			} //숫자 입력 for문 (한 숫자를 시작값으로 프로그램 1번 돌리기)

			program.clear(); //프로그램 하나에 대한 입력 처리 끝(새 프로그램 받아야함)
			
			cout << "\n";
		}
		
		else //프로그램 명령어 등록
		{
			program.push_back(input);
		}
	}

}
