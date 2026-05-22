#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <stack>
#include <windows.h>

using namespace std;

// =====================================================
// Власний простір імен
// =====================================================

namespace MySpace {

    // =====================================================
    // Клас Rational
    // =====================================================

    class Rational {

    private:

        int numerator;
        int denominator;

        int gcd(int a, int b) {

            while (b != 0) {

                int t = b;
                b = a % b;
                a = t;
            }

            return abs(a);
        }

        void reduce() {

            int d = gcd(numerator, denominator);

            numerator /= d;
            denominator /= d;
        }

    public:

        Rational(int n = 0, int d = 1) {

            numerator = n;

            if (d == 0)
                denominator = 1;
            else
                denominator = d;

            reduce();
        }

        // Перевантаження <
        bool operator<(const Rational& r) const {

            return
                (double)numerator / denominator
                <
                (double)r.numerator / r.denominator;
        }

        // Виведення
        friend ostream& operator<<(
            ostream& out,
            const Rational& r) {

            out << r.numerator
                << "/"
                << r.denominator;

            return out;
        }
    };

    // =====================================================
    // ШАБЛОН maxValue
    // =====================================================

    template <typename T>

    T maxValue(T a, T b) {

        return (a < b) ? b : a;
    }

    // =====================================================
    // Власний шаблон Stack
    // =====================================================

    template <typename T>

    class Stack {

    private:

        T data[1000];

        int topIndex;

    public:

        Stack() {

            topIndex = -1;
        }

        // push
        void push(T value) {

            if (topIndex < 999) {

                topIndex++;

                data[topIndex] = value;
            }
        }

        // pop
        void pop() {

            if (topIndex >= 0)
                topIndex--;
        }

        // top
        T top() {

            return data[topIndex];
        }

        // empty
        bool empty() {

            return topIndex == -1;
        }

        // size
        int size() {

            return topIndex + 1;
        }

        // get element
        T get(int index) {

            return data[index];
        }
    };

    // =====================================================
    // Ввід масиву через стек
    // =====================================================

    int inputArray(Stack<int>& st) {

        int x;

        cout << "Вводьте числа (0 - кінець):\n";

        while (true) {

            cin >> x;

            if (x == 0)
                break;

            st.push(x);
        }

        return st.size();
    }

    // =====================================================
    // Ввід double через STL stack
    // =====================================================

    int inputDoubleStack(stack<double>& st) {

        double x;

        cout << "\nВводьте double числа (0 - кінець):\n";

        while (true) {

            cin >> x;

            if (x == 0)
                break;

            st.push(x);
        }

        return st.size();
    }

} // namespace MySpace

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    using namespace MySpace;

    // =================================================
    // 1. maxValue
    // =================================================

    cout << "max int = "
        << maxValue(5, 10)
        << endl;

    cout << "max double = "
        << maxValue(4.5, 2.7)
        << endl;

    cout << "max string = "
        << maxValue(
            string("apple"),
            string("banana"))
        << endl;

    Rational r1(1, 2);
    Rational r2(3, 4);

    cout << "max Rational = "
        << maxValue(r1, r2)
        << endl;

    // =================================================
    // 2. Власний Stack
    // =================================================

    Stack<int> myStack;

    int n =
        inputArray(myStack);

    cout << "\nКількість елементів = "
        << n
        << endl;

    cout << "Елементи:\n";

    for (int i = 0; i < myStack.size(); i++) {

        cout << myStack.get(i)
            << " ";
    }

    cout << endl;

    // =================================================
    // STL stack
    // =================================================

    stack<double> stlStack;

    int k =
        inputDoubleStack(stlStack);

    cout << "\nКількість double = "
        << k
        << endl;

    cout << "Елементи STL stack:\n";

    while (!stlStack.empty()) {

        cout << stlStack.top()
            << " ";

        stlStack.pop();
    }

    cout << endl;

    return 0;
}