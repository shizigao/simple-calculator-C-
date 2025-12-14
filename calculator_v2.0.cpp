#include <iostream>
#include <stack>
#include <unordered_map>
#include <math.h>
#include <string>
#include <vector>

using namespace std;

// 处理 + - * / ( ) ^ log 科学计数法 三角函数 π，能够检测输入的表达式是否符合规则
// 两个栈，一个存符号和操作，一个存数字
// 测试案例:3 - (23 + 8 / 2) -2
//-3.1 + 1.5 * 5.66 / (61.32 / 4.16) - 3.14
// 3 ^ 5 + log3(20) - 2.1e+1
void introduce();				 // 计算器介绍
void show_help();				 // 显示帮助
bool is_operator(char nextchar); // 判断是否是操作数
bool is_number(char nextchar);	 // 判断是否是数字
bool is_char(char nextchar);	 // 判断是否是字符
double calculate(bool &valid);	 // 计算表达式的函数，传入valid用于判断表达式是否合法
void getline()
{ // 将缓冲区的剩余数据读完
	char t = ' ';
	while (t != '\n')
	{
		t = (char)getchar();
	}
}
bool switch_op(char op, stack<double> &nums, stack<char> &ops); // 根据op选择对应的操作
bool add_op(stack<double> &nums, stack<char> &ops);				// 加法操作
bool minus_op(stack<double> &nums, stack<char> &ops);			// 减法操作
bool multi_op(stack<double> &nums, stack<char> &ops);			// 乘法操作
bool divide_op(stack<double> &nums, stack<char> &ops);			// 除法操作
bool power_op(stack<double> &nums, stack<char> &ops);			// 幂操作
bool log_op(stack<double> &nums, stack<char> &ops);				// 对数操作
double calculate_postfix(vector<string> &postfix, bool &valid); // 计算后缀表达式，valid用于传递表达式是否有效

unordered_map<char, int> prior; // C++中的无序字典，用于标识操作符的优先级
vector<string> postfix;			// 后缀表达式

int main()
{
	// 初始化运算符优先级
	prior['+'] = prior['-'] = 1;
	prior['*'] = prior['/'] = 2;
	prior['^'] = prior['l'] = 3;
	prior['('] = prior[')'] = 0;

	introduce(); // 介绍计算器

	while (1)
	{								   // 主循环
		bool valid = true;			   // 判断表达式是否有效
		postfix.clear();			   // 清空后缀表达式
		double res = calculate(valid); // res是计算的结果
		getline();					   // 将缓冲区的剩余数据读完
		if (valid)
		{ // 如果表达式有效，则输出结果
			cout << "后缀表达式：";
			for (auto &token : postfix)
				cout << token << " ";
			cout << endl;
			cout << "后缀表达式计算结果为：" << calculate_postfix(postfix, valid) << endl;
			cout << "直接计算结果为：" << res << endl;
		}
		else
		{ // 如果表达式无效则提示输入有误
			cout << "输入的表达式有误，请重新输入！" << endl;
		}
	}
}

bool add_op(stack<double> &nums, stack<char> &ops)
{ // 加法操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	nums.push(num2 + num1);
	return true;
}
bool minus_op(stack<double> &nums, stack<char> &ops)
{ // 减法操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	nums.push(num2 - num1);
	return true;
}
bool multi_op(stack<double> &nums, stack<char> &ops)
{ // 乘法操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	nums.push(num2 * num1);
	return true;
}
bool divide_op(stack<double> &nums, stack<char> &ops)
{ // 除法操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	nums.push(num2 / num1);
	return true;
}
bool power_op(stack<double> &nums, stack<char> &ops)
{ // 幂操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	nums.push(pow(num2, num1));
	return true;
}
bool log_op(stack<double> &nums, stack<char> &ops)
{ // 对数操作
	if (ops.empty() || nums.empty())
		return false;
	ops.pop();
	double num1 = nums.top();
	nums.pop();
	if (nums.empty())
		return false;
	double num2 = nums.top();
	nums.pop();
	if (num2 <= 0 || num1 <= 0)
	{ // 不能小于或等于0
		return false;
	}
	nums.push(log(num1) / log(num2));
	return true;
}
bool switch_op(char op, stack<double> &nums, stack<char> &ops)
{ // 根据op选择对应的操作
	switch (op)
	{
	case '+':
		postfix.push_back("+");
		return add_op(nums, ops);
	case '-':
		postfix.push_back("-");
		return minus_op(nums, ops);
	case '*':
		postfix.push_back("*");
		return multi_op(nums, ops);
	case '/':
		postfix.push_back("/");
		return divide_op(nums, ops);
	case '^':
		postfix.push_back("^");
		return power_op(nums, ops);
	case 'l':
		postfix.push_back("log");
		return log_op(nums, ops);
	case '(': // 如果是左括号，则直接弹出
		ops.pop();
		return true;
	default:
		return false; // 读入的操作符有误
	}
}
void introduce()
{
	cout << "********************自制计算器*********************" << endl;
	cout << "使用说明：输入待计算的表达式。输入'c'可清空屏幕输出，输入'q'可退出程序" << endl;
	cout << "输出后缀表达式和计算结果" << endl;
	cout << "本计算器支持+,-,*,/,(),幂运算,指数运算,科学计数法,圆周率,三角函数" << endl;
	cout << "输入h查看帮助" << endl
		 << endl;
}
void show_help()
{
	cout << "^表示幂运算，如：3 ^ 4 表示3的4次方，结果为81" << endl;
	cout << "log表示对数运算，如：log4(64)表示对64取4的对数，结果为3" << endl;
	cout << "e或E表示科学计数法，如3e+2表示3*10^2，结果为300，2e-1结果为0.2" << endl;
	cout << "p表示π，如3*p，结果为3π" << endl;
	cout << "sin表示正弦函数，cos表示余弦函数，tan表示正切函数，如sin(p/2)，结果为1" << endl
		 << endl;
}
bool is_operator(char nextchar)
{
	switch (nextchar)
	{
	case '+':
	case '-':
	case '*':
	case '/':
	case '^':
	case 'l':
		return true;
	}
	return false;
}
bool is_number(char nextchar)
{
	return nextchar >= '0' && nextchar <= '9';
}
bool is_char(char nextchar)
{
	return (nextchar >= 'a' && nextchar <= 'z') || (nextchar >= 'A' && nextchar <= 'Z');
}
double calculate(bool &valid)
{
	stack<double> nums;			 // 存放数字的栈
	stack<char> ops;			 // 存放操作符的栈
	ops.push('(');				 // 提前放入一个'('
	bool negative_number = true; // 用于判断单目负运算符

	while (1)
	{								 // 主循环
		char next_char = cin.peek(); // 获取命令行中下一个字符
		if (is_operator(next_char))
		{ // 是操作符
			getchar();
			while (!ops.empty())
			{ // 栈不为空
				char op_pre = ops.top();
				if (prior[op_pre] >= prior[next_char])
				{ // 比较与前一个运算符的优先级
					if (!switch_op(op_pre, nums, ops))
					{ // 如果前一个运算符优先级高，则执行前一个运算符的计算
						valid = false;
						return -1;
					}
				}
				else
					break;
			}
			ops.push(next_char);
		}
		else if (next_char == '(')
		{ // 是左括号
			getchar();
			nums.push(calculate(valid)); // 递归调用，相当于计算一个新的表达式
			if (!valid)
				return -1;
		}
		else if (next_char == ')' || next_char == '\n')
		{ // 遇到有括号或者换行符，则清空栈，并返回
			if (next_char == ')')
				getchar();
			while (ops.top() != '(')
			{
				if (!switch_op(ops.top(), nums, ops))
				{
					valid = false;
					return -1;
				}
			}
			ops.pop();
			if (ops.empty())
				break;
		}
		else if (is_number(next_char))
		{ // 下一个字符是数字
			double num;
			cin >> num;
			char op_pre = ops.top();
			ops.pop();
			if (op_pre == '-' && ops.top() == '(' && negative_number)
				num = -num; // 单目负运算符
			else
				ops.push(op_pre);
			nums.push(num);					   // 将数字压入数字栈
			postfix.push_back(to_string(num)); // 将数字转化为字符串后加入后缀表达式中
			negative_number = false;
		}
		else if (next_char == 'e' || next_char == 'E')
		{ // 科学计数法
			getchar();
			next_char = cin.peek();
			if (next_char == '+' || next_char == '-')
			{
				char sign = next_char;
				getchar();
				next_char = cin.peek();
				if (is_number(next_char))
				{ // 下一个字符是数字
					double num;
					cin >> num;
					if (sign == '-')
						num = -num;
					ops.push('*'); // 压入一个*，因为科学计数法a*10^b需要一个乘法操作
					postfix.push_back("*");
					nums.push(pow(10, num));				  // 将10^num压入数字栈
					postfix.push_back(to_string(nums.top())); // 将数字转化为字符串后加入后缀表达式中
					if (!switch_op('*', nums, ops))
					{ /// 执行乘法操作
						valid = false;
						return -1;
					}
				}
				else
				{
					valid = false;
					return -1;
				}
			}
			else
			{
				valid = false;
				return -1;
			}
		}
		else if (next_char == 's')
		{ // sin
			while (next_char != '(')
			{
				getchar();
				next_char = cin.peek();
			}
			getchar();
			double res = calculate(valid);
			postfix.push_back("sin");
			nums.push(sin(res));
			if (!valid)
				return -1;
		}
		else if (next_char == 'c')
		{ // cos
			while (next_char != '(')
			{
				getchar();
				next_char = cin.peek();
			}
			getchar();
			double res = calculate(valid);
			postfix.push_back("cos");
			nums.push(cos(res));
			if (!valid)
				return -1;
		}
		else if (next_char == 't')
		{ // tan
			while (next_char != '(')
			{
				getchar();
				next_char = cin.peek();
			}
			getchar();
			double res = calculate(valid);
			postfix.push_back("tan");
			nums.push(tan(res));
			if (!valid)
				return -1;
		}
		else if (next_char == 'p')
		{										 // π圆周率
			double num = 3.14159265358979323846; // 用double近似值
			getchar();
			char op_pre = ops.top();
			ops.pop();
			if (op_pre == '-' && ops.top() == '(' && negative_number)
				num = -num;
			else
				ops.push(op_pre);
			nums.push(num);
			postfix.push_back(to_string(num));
			negative_number = false;
		}
		else if (next_char == 'q')
		{ // 退出程序
			cout << "欢迎下次使用" << endl;
			exit(0);
		}
		else if (next_char == 'c')
		{ // 清空屏幕
			system("cls");
			introduce();
		}
		else if (next_char == 'h')
		{ // 显示帮助
			getchar();
			getchar();
			show_help();
		}
		else
		{ // 会忽略不是以上字符的字符，有一定容错性
			getchar();
		}
	}
	// 最后还要判断一下栈里的元素是否刚好能完成计算
	if (nums.empty())
	{
		valid = false;
		return -1;
	}
	double res = nums.top();
	nums.pop();
	if (!nums.empty())
	{
		valid = false;
		return -1;
	}
	return res; // 返回结果
}

//---------------------------------------------------------
// 计算后缀表达式
//---------------------------------------------------------
double calculate_postfix(vector<string> &postfix, bool &valid)
{
	stack<double> st;

	for (auto &token : postfix)
	{ // 遍历后缀表达式中的字符串
		if (token == "+" || token == "-" || token == "*" || token == "/" ||
			token == "^" || token == "log" || token == "sin" ||
			token == "cos" || token == "tan")
		{

			if ((token == "sin" || token == "cos" || token == "tan"))
			{ // 处理三角函数(单目运算符)
				if (st.size() < 1)
				{
					valid = false;
					return -1;
				}
				double a = st.top();
				st.pop();
				if (token == "sin")
					st.push(sin(a));
				else if (token == "cos")
					st.push(cos(a));
				else if (token == "tan")
					st.push(tan(a));
			}
			else
			{ // 处理四则运算符和逻辑运算符(双目运算符)
				if (st.size() < 2)
				{
					valid = false;
					return -1;
				}
				double a = st.top();
				st.pop();
				double b = st.top();
				st.pop();
				if (token == "+")
					st.push(b + a);
				else if (token == "-")
					st.push(b - a);
				else if (token == "*")
					st.push(b * a);
				else if (token == "/")
					st.push(b / a);
				else if (token == "^")
					st.push(pow(b, a));
				else if (token == "log")
				{
					if (b <= 0 || a <= 0)
					{
						valid = false;
						return -1;
					}
					st.push(log(a) / log(b));
				}
			}
		}
		else
		{
			try
			{
				st.push(stod(token));
			}
			catch (...)
			{
				valid = false;
				return -1;
			}
		}
	}
	// 最后栈中应该只有一个元素，即结果
	if (st.size() != 1)
	{
		valid = false;
		return -1;
	}
	return st.top(); // 返回结果
}
