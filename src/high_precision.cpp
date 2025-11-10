#include<cstdio>
#include<iostream>
#include<string>
#include <limits>
using namespace std;

const int LEN = 1004;
using BigMeowInt = int[LEN];

//TODO : negative
BigMeowInt a, b, c, d;

void clear(BigMeowInt bi) {
    for (int i = 0; i < LEN; i++) bi[i] = 0;
}

bool validate_input(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

void read(BigMeowInt arr) {
    string input;
    cin >> input;
    
    if (!validate_input(input)) {
        cout << "错误：输入必须为纯数字！" << endl;
        clear(arr);
        return;
    }
    
    size_t start = input.find_first_not_of('0');
    if (start == string::npos) {
        clear(arr); 
        return;
    }
    input = input.substr(start);
    
    int len = input.length();
    for (int i = len - 1, j = 0; i >= 0; i--, j++)
        arr[j] = input[i] - '0';
}

void print(BigMeowInt bi) {
    int i;
    for (i = LEN - 1; i >= 1; i--)
        if (bi[i] != 0)
            break;

	if (i < 0) {
        cout << "0";
        return;
    }
	
    for (; i >= 0; i--) cout << bi[i];
}

int compare(BigMeowInt a, BigMeowInt b) {
    for (int i = LEN - 1; i >= 0; i--) {
        if (a[i] > b[i]) return 1;
        if (a[i] < b[i]) return -1;
    }
    return 0;
}

void add(BigMeowInt a, BigMeowInt b, BigMeowInt result) {
    clear(result);
    for (int i = 0; i < LEN - 1; i++) {
        result[i] += a[i] + b[i];
        if (result[i] >= 10) {
            result[i + 1] += result[i] / 10;
            result[i] %= 10;
        }
    }
}

void sub(BigMeowInt a, BigMeowInt b, BigMeowInt result) {
    clear(result);
    for (int i = 0; i < LEN - 1; i++) {
        result[i] += a[i] - b[i];
        if (result[i] < 0) {
            result[i + 1] -= 1;
            result[i] += 10;
        }
    }
}

void mul(BigMeowInt a, BigMeowInt b, BigMeowInt result) {
    clear(result);
    
    for (int i = 0; i < LEN - 1; i++) {
        if (a[i] == 0) continue;
        
        for (int j = 0; j < LEN - 1 - i; j++) {
            if (b[j] == 0) continue;
            
            result[i + j] += a[i] * b[j];
        }
    }
    
    for (int i = 0; i < LEN - 1; i++) {
        if (result[i] >= 10) {
            result[i + 1] += result[i] / 10;
            result[i] %= 10;
        }
    }
}

bool greater_eq(BigMeowInt a, BigMeowInt b, int last_dg, int len) {
    if (a[last_dg + len] != 0) return true;
    for (int i = len - 1; i >= 0; i--) {
        if (a[last_dg + i] > b[i]) return true;
        if (a[last_dg + i] < b[i]) return false;
    }
    return true;
}

void div(BigMeowInt a, BigMeowInt b, BigMeowInt quotient, BigMeowInt remainder) {
    clear(quotient);
    clear(remainder);
    
    int la, lb;
    for (la = LEN - 1; la > 0; la--)
        if (a[la - 1] != 0) break;
    for (lb = LEN - 1; lb > 0; lb--)
        if (b[lb - 1] != 0) break;
    if (lb == 0) {
        puts("> <");
        return;
    }
    for (int i = 0; i < la; i++) remainder[i] = a[i];
    for (int i = la - lb; i >= 0; i--) {
        while (greater_eq(remainder, b, i, lb)) {
            for (int j = 0; j < lb; j++) {
				if (i + j < LEN) {  // 边界检查 TODO: Better soultion?
                    remainder[i + j] -= b[j];
                    if (remainder[i + j] < 0) {
                        remainder[i + j + 1] -= 1;
                        remainder[i + j] += 10;
                    }
			    }
            }
            if (i < LEN) quotient[i] += 1;
        }
    }
}

void printWelcomeMessage() {
    for (int i = 1; i <= 20; i++) cout << " ";
    cout << "欢迎使用雾月写的第一台bug超多的蒟蒻计算器QAQ";
    for (int i = 1; i <= 20; i++) cout << " ";
    cout << '\n' << '\n';
}

void printMenu() {
    cout << "请选择运算类型：" << endl;
    cout << "1. 加法运算" << endl;
    cout << "2. 减法运算" << endl;
    cout << "3. 乘法运算" << endl;
    cout << "4. 除法运算" << endl;
    cout << "请输入选项 (1-4): ";
}

int main() {
    printWelcomeMessage();
    printMenu();
    
    int choice;
	
	while (true) {
        cin >> choice;
        
        if (choice >= 1 && choice <= 4) {
            break; 
        } else {
            cout <<  "qaq功能还未开发qaq" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    
    switch (choice) {
        case 1:
            cout << "=== 加法运算 ===" << endl;
            cout << "请输入第一个加数: ";
            read(a);
            cout << "请输入第二个加数: ";
            read(b);
            add(a, b, c);
            print(a);
            cout << " + ";
            print(b);
            cout << " = ";
            print(c);
            cout << endl;
            break;
            
        case 2:
            cout << "=== 减法运算 ===" << endl;
            cout << "请输入被减数: ";
            read(a);
            cout << "请输入减数: ";
            read(b);
            sub(a, b, c);
            print(a);
            cout << " - ";
            print(b);
            cout << " = ";
            print(c);
            cout << endl;
            break;
            
        case 3:
            cout << "=== 乘法运算 ===" << endl;
            cout << "请输入第一个乘数: ";
            read(a);
            cout << "请输入第二个乘数: ";
            read(b);
            mul(a, b, c);
            print(a);
            cout << " * ";
            print(b);
            cout << " = ";
            print(c);
            cout << endl;
            break;
            
        case 4:
            cout << "=== 除法运算 ===" << endl;
            cout << "请输入被除数: ";
            read(a);
            cout << "请输入除数: ";
            read(b);
            div(a, b, c, d);
            print(a);
            cout << " / ";
            print(b);
            cout << " = ";
            print(c);
            cout << " ...... ";
            print(d);
            cout << endl;
            break;
    }
    
    cout << endl << "好高兴来使用计算器！好耶ヽ(✿ﾟ▽ﾟ)ノ" << endl;
    return 0;
}