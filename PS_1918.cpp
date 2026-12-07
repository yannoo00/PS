#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>
#include <stack>

using namespace std;

string infix, postfix;
stack<char> oper;

int main()
{
	 cin >> infix;

/* 문자를 만나면 postfix += content;
oper일 경우 stack의 top과 비교
	 - content가 top보다 우선순위가 더 낮은 oper일 경우 현재까지의 stack 내용 pop
	 - 같을 경우 push
bracket인 경우 
	 - '('는 그냥 push
	 - ')'만나면 스택의 '('만날 때까지 pop
------------------------------------------
a+b+c+d = abcd+++ 가 아니라
ab+c+d+ 가 되어야 계산 순서가 동일함(분배법칙이 허락된다 해도 계산 순서 지켜야함)
a+b*c  = abc*+
a+b+c = ab+c+
*/

	 int len = infix.length();
	 char content;

	 for(int i=0; i<len; i++)
	 {
	 content = infix[i];
//cout << content << endl;
	 
	 if(content == '*' || content ==  '/' )
	 {
	 if(!oper.empty())
	 {
	 char top = oper.top();
	 
	 if(top=='*' || top =='/')
	 {
	 postfix += top;
	 oper.pop();
	 }
	 }

	 oper.push(content);
//cout << "here" << endl;
	 }

	 else if(content == '+' || content == '-')
	 {
	 if(!oper.empty())
	 {
	 char top = oper.top();

	 if(top == '*' || top == '/')
	 {
	 while(!oper.empty())
	 {
	 char temp = oper.top();

	 if(temp == '(') break;

	 postfix += temp;
	 oper.pop();
	 }
	 }
	 else if(top =='+' || top=='-')
	 {
	 postfix += top;
	 oper.pop();
	 }
	 }
	 oper.push(content);
	 }

	 else if(content == '(')
	 {
	 oper.push(content);
	 }

	 else if(content == ')')
	 {
	 while(oper.top()!='(')
	 {
	 char temp = oper.top();
	 postfix += temp;
	 oper.pop();
	 }
	 oper.pop();
	 }

	 else //문자인 경우
	 {
	 postfix += content;
	 }
	 }

	 while(!oper.empty())
	 {
	 postfix += oper.top();
	 oper.pop();
	 }

	 cout << postfix;
}
