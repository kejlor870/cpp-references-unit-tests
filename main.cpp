#include <iostream>
#include <stdexcept>
#include <string>

#include "swap_utils.h"

using namespace std;

// Program demonstracyjny (kompilować osobno od testy.cpp, bo doctest tworzy własne main()).
int main() {
    int x = 1;
    int y = 2;

    swapWsk(&x, &y); // x = 2, y = 1
    cout << "Po swapWsk: x=" << x << " y=" << y << '\n';

    swapRef(x, y);   // x = 1, y = 2
    cout << "Po swapRef: x=" << x << " y=" << y << '\n';

    int a = 10;
    int b = -3;
    sortujPareRef(a, b); // a = -3, b = 10
    cout << "Po sortujPareRef: a=" << a << " b=" << b << '\n';

    string pusty;
    string napis = "AiSD";
    swapRef(pusty, napis); // pusty = "AiSD", napis = ""
    cout << "Po swapRef(string): pusty=\"" << pusty << "\" napis=\"" << napis << "\"\n";

    try {
        swapWsk<int>(nullptr, &x);
    } catch (const invalid_argument& e) {
        cout << "Przechwycono wyjatek: " << e.what() << '\n';
    }

    return 0;
}
