#include <iostream>
#include<stack>
using namespace std;

struct typeValue {
	char type;
	double value;
};

bool maths(stack <typeValue>& numStack, stack <typeValue>& operStack, typeValue& item) {
	double a, b, c;
	a = numStack.top().value;
	numStack.pop();

	switch (operStack.top().type) {
	case '+':
		b = numStack.top().value;
		numStack.pop();
		c = a + b;
		item.type = '0';
		item.value = c;
		numStack.push(item);
		operStack.pop();
		break;
	case '-':
		b = numStack.top().value;
		numStack.pop();
		c = b - a;
		item.type = '0';
		item.value = c;
		numStack.push(item);
		operStack.pop();
		break;
	case '*':
		b = numStack.top().value;
		numStack.pop();
		c = a * b;
		item.type = '0';
		item.value = c;
		numStack.push(item);
		operStack.pop();
		break;
	case '/':
		b = numStack.top().value;
		
		if (a == 0) {
			numStack.pop();
			cerr << "Error. Division by zero !" << endl;
			return false;
		}
		else {
			c = b / a;
			item.type = '0';
			item.value = c;
			numStack.push(item);
			operStack.pop();
			break;
		}
	default:
		cerr << "Error. Wrong operation !" << endl;
		return false;
	}
	return true;
}

int operPriority(char ch) {
	if (ch == '+' || ch == '-')
		return 1;
	if (ch == '*' || ch == '/')
		return 2;
	else
		return 0;
}

int main() {
	char ch;
	double val;
	bool flag = 1;

	cout << "Enter expression: \n" << endl;

	typeValue item;

	stack <typeValue> numStack;
	stack <typeValue> operStack;

	while (true)
	{
		ch = cin.peek();
		if (ch == '\n')
			break;

		if (ch == ' ') {
			cin.ignore();
			continue;
		}

		if (ch >= '0' && ch <= '9' || ch == '-' && flag == 1) {
			cin >> val;
			item.type = '0';
			item.value = val;
			numStack.push(item);
			flag = 0;
			continue;
		}

		if (ch == '+' || ch == '-' && flag == 0 || ch == '*' || ch == '/') {
			if (operStack.size() == 0) {
				item.type = ch;
				item.value = 0;
				operStack.push(item);
				cin.ignore();
				continue;
			}

			if (operStack.size() != 0 && operPriority(ch) > operPriority(operStack.top().type)) {
				item.type = ch;
				item.value = 0;
				operStack.push(item);
				cin.ignore();
				continue;
			}

			if (operStack.size() != 0 && operPriority(ch) <= operPriority(operStack.top().type)) {
				if (maths(numStack, operStack, item) == false) {
					cerr << "Something went wrong !" << endl;
					return 0;
				}
				continue;
			}
		}

		if (ch == '(') {
			item.type = ch;
			item.value = 0;
			operStack.push(item);
			cin.ignore();
			continue;
		}
		if (ch == ')') {
			while (operStack.top().type != '(') {
				if (maths(numStack, operStack, item) == false) {
					cerr << "Something went wrong !" << endl;
					return 0;
				}
				else
					continue;
			}
			operStack.pop();
			cin.ignore();
			continue;
		}
		else {
			cerr << "Entered wrong expression !" << endl;
			return 0;
		}
	}
	
	while (operStack.size() != 0) {
		if (maths(numStack, operStack, item) == false) {
			cerr << "Something went wrong !" << endl;
			return 0;
		}
		else
			continue;
	}
		

	cout << "\nAnswer: " << numStack.top().value << endl;


}