#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN // doctest sam tworzy main()
#include "doctest.h"
#include "swap_utils.h"

#include <limits>
#include <stdexcept>
#include <string>

using namespace std;

// ---- TESTY: swapWsk ----

TEST_CASE("swapWsk: zamienia dwie różne dodatnie liczby (AAA)") {
    // Arrange – przygotuj dane wejściowe i wyniki oczekiwane
    int x = 1;
    int y = 2;
    int oczekiwaneX = 2;
    int oczekiwaneY = 1;

    // Act – wywołaj testowaną funkcję
    swapWsk(&x, &y);

    // Assert – porównaj wynik z oczekiwanym
    CHECK(x == oczekiwaneX);
    CHECK(y == oczekiwaneY);
}

TEST_CASE("swapWsk: liczby ujemne i zero") {
    int x = -15;
    int y = 0;

    swapWsk(&x, &y);

    CHECK(x == 0);
    CHECK(y == -15);
}

TEST_CASE("swapWsk: wartości brzegowe typu int (INT_MIN i INT_MAX)") {
    int x = numeric_limits<int>::min();
    int y = numeric_limits<int>::max();

    swapWsk(&x, &y);

    CHECK(x == numeric_limits<int>::max());
    CHECK(y == numeric_limits<int>::min());
}

TEST_CASE("swapWsk: dwie różne zmienne o tej samej wartości") {
    int x = 42;
    int y = 42;

    swapWsk(&x, &y);

    CHECK(x == 42);
    CHECK(y == 42);
}

TEST_CASE("swapWsk: aliasowanie (ten sam wskaźnik nie zeruje zmiennej)") {
    int x = 7;

    swapWsk(&x, &x);

    CHECK(x == 7);
}

TEST_CASE("swapWsk: podwójna zamiana przywraca wartości początkowe") {
    int x = 5;
    int y = -9;

    swapWsk(&x, &y);
    swapWsk(&x, &y);

    CHECK(x == 5);
    CHECK(y == -9);
}

TEST_CASE("swapWsk: przekazanie nullptr zgłasza wyjątek invalid_argument") {
    int x = 10;

    CHECK_THROWS_AS(swapWsk<int>(nullptr, &x), invalid_argument);
    CHECK_THROWS_AS(swapWsk<int>(&x, nullptr), invalid_argument);
    CHECK_THROWS_AS(swapWsk<int>(nullptr, nullptr), invalid_argument);
    CHECK(x == 10); // zmienna nie powinna zostać zmodyfikowana
}

TEST_CASE("swapWsk: poprawne wskaźniki nie zgłaszają wyjątku") {
    int x = 1;
    int y = 2;

    CHECK_NOTHROW(swapWsk(&x, &y));
}

// ---- TESTY: swapRef ----

TEST_CASE("swapRef: zamienia dwie różne dodatnie liczby (AAA)") {
    // Arrange
    int x = 1;
    int y = 2;
    int oczekiwaneX = 2;
    int oczekiwaneY = 1;

    // Act
    swapRef(x, y);

    // Assert
    CHECK(x == oczekiwaneX);
    CHECK(y == oczekiwaneY);
}

TEST_CASE("swapRef: liczby ujemne i zero") {
    int x = -100;
    int y = 0;

    swapRef(x, y);

    CHECK(x == 0);
    CHECK(y == -100);
}

TEST_CASE("swapRef: wartości brzegowe typu int (INT_MIN i INT_MAX)") {
    int x = numeric_limits<int>::min();
    int y = numeric_limits<int>::max();

    swapRef(x, y);

    CHECK(x == numeric_limits<int>::max());
    CHECK(y == numeric_limits<int>::min());
}

TEST_CASE("swapRef: aliasowanie (ta sama zmienna)") {
    int x = 123;

    swapRef(x, x);

    CHECK(x == 123);
}

TEST_CASE("swapRef: podwójna zamiana przywraca wartości początkowe") {
    int x = -4;
    int y = 9;

    swapRef(x, y);
    swapRef(x, y);

    CHECK(x == -4);
    CHECK(y == 9);
}

TEST_CASE("swapRef: zamiana pierwszego i ostatniego elementu tablicy") {
    int t[] = {10, 20, 30, 40};

    swapRef(t[0], t[3]);

    CHECK(t[0] == 40);
    CHECK(t[1] == 20);
    CHECK(t[2] == 30);
    CHECK(t[3] == 10);
}

TEST_CASE("swapWsk i swapRef: naprzemienne wywołanie przywraca stan początkowy") {
    int x = 1;
    int y = 2;

    swapWsk(&x, &y);
    CHECK(x == 2);
    CHECK(y == 1);

    swapRef(x, y);
    CHECK(x == 1);
    CHECK(y == 2);
}

// ---- TESTY: sortujPareRef ----

TEST_CASE("sortujPareRef: zamienia gdy pierwsza wartość jest większa") {
    int a = 10;
    int b = -3;

    sortujPareRef(a, b);

    CHECK(a == -3);
    CHECK(b == 10);
}

TEST_CASE("sortujPareRef: brak zmian gdy para jest już posortowana") {
    int a = 2;
    int b = 8;

    sortujPareRef(a, b);

    CHECK(a == 2);
    CHECK(b == 8);
}

TEST_CASE("sortujPareRef: przypadek brzegowy gdy obie wartości są równe") {
    int a = 5;
    int b = 5;

    sortujPareRef(a, b);

    CHECK(a == 5);
    CHECK(b == 5);
}

TEST_CASE("sortujPareRef: wartości brzegowe INT_MAX i INT_MIN") {
    int a = numeric_limits<int>::max();
    int b = numeric_limits<int>::min();

    sortujPareRef(a, b);

    CHECK(a == numeric_limits<int>::min());
    CHECK(b == numeric_limits<int>::max());
}

// ---- TESTY: przypadki brzegowe ----

TEST_CASE("swapRef (double): zamiana liczb zmiennoprzecinkowych") {
    double a = -3.5;
    double b = 0.0;

    swapRef(a, b);

    CHECK(a == doctest::Approx(0.0));
    CHECK(b == doctest::Approx(-3.5));
}

TEST_CASE("swapWsk (double): zamiana oraz wyjątek dla nullptr") {
    double a = 1.25;
    double b = 9.75;

    swapWsk(&a, &b);
    CHECK(a == doctest::Approx(9.75));
    CHECK(b == doctest::Approx(1.25));

    CHECK_THROWS_AS(swapWsk<double>(nullptr, &a), invalid_argument);
}

TEST_CASE("swapRef (char): zamiana znaków") {
    char a = 'A';
    char b = 'z';

    swapRef(a, b);

    CHECK(a == 'z');
    CHECK(b == 'A');
}

TEST_CASE("swapRef (string): zamiana pustego i niepustego napisu") {
    string a = "";
    string b = "AiSD";

    swapRef(a, b);

    CHECK(a == "AiSD");
    CHECK(b.empty());
}

TEST_CASE("swapRef (string): zamiana dwóch pustych napisów i aliasowanie") {
    string p1;
    string p2;
    swapRef(p1, p2);
    CHECK(p1.empty());
    CHECK(p2.empty());

    string s = "test";
    swapRef(s, s);
    CHECK(s == "test");
}

TEST_CASE("swapWsk (string): zamiana napisów oraz wyjątek dla nullptr") {
    string s1 = "pierwszy";
    string s2 = "";

    swapWsk(&s1, &s2);
    CHECK(s1.empty());
    CHECK(s2 == "pierwszy");

    CHECK_THROWS_AS(swapWsk<string>(&s1, nullptr), invalid_argument);
    CHECK_THROWS_AS(swapWsk<string>(nullptr, &s2), invalid_argument);
}
