#include<cstdio>
#include<iostream>
#include<string>
using namespace std;

const int LEN = 1004;
int a[LEN], b[LEN], c[LEN],d[LEN];

void clear(int a[]) {
	for (int i = 0; i < LEN; i++) a[i] = 0;
}
void read(int a[]) {
	string A;
	cin >> A;
	int len = A.length();
	for (int i = len - 1, j = 0; i >= 0; i--, j++)
		a[j] = A[i] - '0';
}
void print(int a[]) {
	int i;
	for (i = LEN - 1; i >= 1; i--)
		if (a[i] != 0)
			break;
	for (; i >= 0; i--) cout << a[i];
}
void add(int a[],int b[],int c[]) {
	clear(c);
	for (int i = 0; i < LEN - 1; i++) {
		c[i] += a[i] + b[i];
		if (c[i] >= 10) {
			c[i + 1] += c[i]/10;
			c[i] %= 10;
		}
	}
}
void sub(int a[], int b[], int c[]) {
	clear(c);
	for (int i = 0; i < LEN - 1; i++) {
		c[i] += a[i] - b[i];
		if (c[i] < 0) {
			c[i + 1] -= 1;
			c[i] += 10;
		}
	}
}
void mul(int a[], int b[], int c[]) {
	clear(c);
	for (int i = 0; i < LEN - 1; i++) {
		for (int j = 0; j <= i; j++)
			c[i] += a[j] * b[i - j];
		if (c[i] >= 10) {
			c[i + 1] += c[i] / 10;
			c[i] %= 10;
		}
	}
}
bool greater_eq(int a[], int b[], int last_dg, int len) {
	if (a[last_dg + len] != 0) return true;
	for (int i = len - 1; i >= 0; i--) {
		if (a[last_dg + i] > b[i]) return true;
		if (a[last_dg + i] < b[i]) return false;
	}return true;
}
void div(int a[], int b[], int c[], int d[]) {
	clear(c);
	clear(d);
	int la, lb;
	for (la = LEN - 1; la > 0; la--)
		if (a[la - 1] != 0) break;
	for (lb = LEN - 1; lb > 0; lb--)
		if (b[lb - 1] != 0) break;
	if (lb == 0) {
		puts("> <");
		return;
	}
	for (int i = 0; i < la; i++) d[i] = a[i];
	for (int i = la - lb; i >= 0; i--) {
		while (greater_eq(d, b, i, lb)) {
			for (int j = 0; j < lb; j++) {
				d[i + j] -= b[j];
				if (d[i + j] < 0) {
					d[i + j + 1] -= 1;
					d[i + j] += 10;
				}
			}c[i] += 1;
		}
	}
}

int main()
{
	for (int i = 1; i <= 20; i++)
		cout << " ";
	cout << "欢迎使用雾月写的第一台bug超多的蒟蒻计算器QAQ";
	for (int i = 1; i <= 20; i++)
		cout << " ";
	cout <<'\n'<<'\n' << "1.加法运算" << '\n';
	cout << "2.减法运算"<<'\n'<<"3.乘法运算"<<'\n'<<"4.除法运算\n";
	int an;
	cin >> an;
	if (an < 1 || an>4) cout << "qaq功能还未开发qaq";
	switch (an) {
	    case 1:
			cout << "请输入加数一"<<'\n';
			read(a);
			cout << "请输入加数二"<<'\n';
			read(b);
			add(a, b, c);
			print(a);
			cout << '+';
			print(b);
			cout << '=';
			print(c);
			cout << '\n';
			break;
		case 2:
			cout << "请输入被减数" << '\n';
			read(a);
			cout << "请输入减数" << '\n';
			read(b);
			sub(a, b, c);
			print(a);
			cout << '-';
			print(b);
			cout << '=';
			print(c);
			break;
		case 3:
			cout << "请输入乘数一" << '\n';
			read(a);
			cout << "请输入乘数二" << '\n';
			read(b);
			mul(a, b, c);
			print(a);
			cout << '*';
			print(b);
			cout << '=';
			print(c);
			break;
		case 4:
			cout << "请输入被除数" << '\n';
			read(a);
			cout << "请输入除数" << '\n';
			read(b);
			div(a, b, c, d);
			print(a);
			cout << '/';
			print(b);
			cout << '=';
			print(c);
			cout << ".....";
			print(d);
			break;
	}
	return 0;
}