#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN // doctest sam tworzy main()
#include "doctest.h"
#include "swap_utils.h"

#include <limits>
#include <stdexcept>
#include <string>

using namespace std;

// ============================================================================
// 1. TESTY: swapWsk<T>(T* a, T* b)
// ============================================================================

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

TEST_CASE("swapWsk: dwie liczby ujemne") {
    int x = -10;
    int y = -3;

    swapWsk(&x, &y);

    CHECK(x == -3);
    CHECK(y == -10);
}

TEST_CASE("swapWsk: liczba ujemna i zero") {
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

TEST_CASE("swapWsk: zamiana pierwszego i ostatniego elementu tablicy") {
    int t[] = {10, 20, 30, 40};

    swapWsk(&t[0], &t[3]);

    CHECK(t[0] == 40);
    CHECK(t[1] == 20);
    CHECK(t[2] == 30);
    CHECK(t[3] == 10);
}

TEST_CASE("swapWsk: poprawne wskaźniki (REQUIRE) nie zgłaszają wyjątku") {
    int x = 1;
    int y = 2;
    int* p1 = &x;
    int* p2 = &y;

    REQUIRE(p1 != nullptr);
    REQUIRE(p2 != nullptr);
    CHECK_NOTHROW(swapWsk(p1, p2));
    CHECK(*p1 == 2);
    CHECK(*p2 == 1);
}

TEST_CASE("swapWsk: przekazanie nullptr dla int zgłasza invalid_argument") {
    int x = 10;

    CHECK_THROWS_AS(swapWsk<int>(nullptr, &x), invalid_argument);
    CHECK(x == 10); // nieudane wywołanie nie modyfikuje zmiennej

    CHECK_THROWS_AS(swapWsk<int>(&x, nullptr), invalid_argument);
    CHECK(x == 10);

    CHECK_THROWS_AS(swapWsk<int>(nullptr, nullptr), invalid_argument);
}

TEST_CASE("swapWsk (double): zamiana, aliasowanie i nullptr") {
    double a = -3.5;
    double b = 0.0;

    swapWsk(&a, &b);
    CHECK(a == doctest::Approx(0.0));
    CHECK(b == doctest::Approx(-3.5));

    swapWsk(&a, &a);
    CHECK(a == doctest::Approx(0.0));

    CHECK_THROWS_AS(swapWsk<double>(nullptr, &a), invalid_argument);
    CHECK_THROWS_AS(swapWsk<double>(&a, nullptr), invalid_argument);
}

TEST_CASE("swapWsk (char): zamiana znaków i nullptr") {
    char a = 'A';
    char b = 'z';

    swapWsk(&a, &b);
    CHECK(a == 'z');
    CHECK(b == 'A');

    CHECK_THROWS_AS(swapWsk<char>(nullptr, &b), invalid_argument);
}

TEST_CASE("swapWsk (string): pusty napis, dwa niepuste, aliasowanie i nullptr") {
    string pusty;
    string tekst = "pierwszy";

    swapWsk(&pusty, &tekst);
    CHECK_FALSE(pusty.empty());
    CHECK(pusty == "pierwszy");
    CHECK(tekst.empty());

    string s1 = "ala";
    string s2 = "kot";
    swapWsk(&s1, &s2);
    CHECK(s1 == "kot");
    CHECK(s2 == "ala");

    swapWsk(&s1, &s1);
    CHECK(s1 == "kot");

    CHECK_THROWS_AS(swapWsk<string>(&s1, nullptr), invalid_argument);
    CHECK_THROWS_AS(swapWsk<string>(nullptr, &s2), invalid_argument);
}

// ============================================================================
// 2. TESTY: swapRef<T>(T& a, T& b)
// ============================================================================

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

TEST_CASE("swapRef: dwie liczby ujemne") {
    int x = -7;
    int y = -2;

    swapRef(x, y);

    CHECK(x == -2);
    CHECK(y == -7);
}

TEST_CASE("swapRef: liczba ujemna i zero") {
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

TEST_CASE("swapRef: dwie różne zmienne o tej samej wartości") {
    int x = 42;
    int y = 42;

    swapRef(x, y);

    CHECK(x == 42);
    CHECK(y == 42);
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

TEST_CASE("swapRef: nie zgłasza wyjątku") {
    int x = 3;
    int y = 8;

    CHECK_NOTHROW(swapRef(x, y));
    CHECK(x == 8);
    CHECK(y == 3);
}

TEST_CASE("swapRef (double): zamiana i aliasowanie") {
    double a = -3.5;
    double b = 0.0;

    swapRef(a, b);
    CHECK(a == doctest::Approx(0.0));
    CHECK(b == doctest::Approx(-3.5));

    swapRef(a, a);
    CHECK(a == doctest::Approx(0.0));
}

TEST_CASE("swapRef (char): zamiana różnych i równych znaków") {
    char a = 'A';
    char b = 'z';

    swapRef(a, b);
    CHECK(a == 'z');
    CHECK(b == 'A');

    char c = 'X';
    swapRef(c, c);
    CHECK(c == 'X');
}

TEST_CASE("swapRef (string): zamiana pustego i niepustego napisu") {
    string a;
    string b = "AiSD";

    swapRef(a, b);

    CHECK_FALSE(a.empty());
    CHECK(a == "AiSD");
    CHECK(b.empty());
}

TEST_CASE("swapRef (string): dwa puste napisy, dwa niepuste i aliasowanie") {
    string p1;
    string p2;
    swapRef(p1, p2);
    CHECK(p1.empty());
    CHECK(p2.empty());

    string s1 = "start";
    string s2 = "koniec";
    swapRef(s1, s2);
    CHECK(s1 == "koniec");
    CHECK(s2 == "start");

    swapRef(s1, s1);
    CHECK(s1 == "koniec");
}

// ============================================================================
// 3. TESTY: sortujPareRef(int& mniejszy, int& wiekszy)
// ============================================================================

TEST_CASE("sortujPareRef: zamienia gdy pierwsza wartość jest większa (AAA)") {
    // Arrange
    int a = 10;
    int b = -3;

    // Act
    sortujPareRef(a, b);

    // Assert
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

TEST_CASE("sortujPareRef: dwie liczby ujemne") {
    int a = -2;
    int b = -10;

    sortujPareRef(a, b);

    CHECK(a == -10);
    CHECK(b == -2);
}

TEST_CASE("sortujPareRef: granice warunku (b - 1, b, b + 1)") {
    int a1 = 4, b1 = 5;
    sortujPareRef(a1, b1);
    CHECK(a1 == 4);
    CHECK(b1 == 5);

    int a2 = 5, b2 = 5;
    sortujPareRef(a2, b2);
    CHECK(a2 == 5);
    CHECK(b2 == 5);

    int a3 = 6, b3 = 5;
    sortujPareRef(a3, b3);
    CHECK(a3 == 5);
    CHECK(b3 == 6);
}

TEST_CASE("sortujPareRef: przypadki z zerem") {
    int a = 0, b = -1;
    sortujPareRef(a, b);
    CHECK(a == -1);
    CHECK(b == 0);

    int c = 1, d = 0;
    sortujPareRef(c, d);
    CHECK(c == 0);
    CHECK(d == 1);

    int e = 0, f = 0;
    sortujPareRef(e, f);
    CHECK(e == 0);
    CHECK(f == 0);
}

TEST_CASE("sortujPareRef: wartości brzegowe INT_MAX i INT_MIN") {
    int a = numeric_limits<int>::max();
    int b = numeric_limits<int>::min();

    sortujPareRef(a, b);

    CHECK(a == numeric_limits<int>::min());
    CHECK(b == numeric_limits<int>::max());
}

TEST_CASE("sortujPareRef: aliasowanie (ta sama zmienna)") {
    int x = 15;

    sortujPareRef(x, x);

    CHECK(x == 15);
}

TEST_CASE("sortujPareRef: idempotentność (drugie wywołanie nie zmienia wyniku)") {
    int a = 9;
    int b = 3;

    sortujPareRef(a, b);
    sortujPareRef(a, b);

    CHECK(a == 3);
    CHECK(b == 9);
}

TEST_CASE("sortujPareRef: porządkowanie elementów tablicy i brak wyjątku") {
    int t[] = {20, 5, 100};

    CHECK_NOTHROW(sortujPareRef(t[0], t[1]));
    CHECK(t[0] == 5);
    CHECK(t[1] == 20);
    CHECK(t[2] == 100);
}

// ============================================================================
// 4. TESTY WSPÓŁPRACY FUNKCJI
// ============================================================================

TEST_CASE("swapWsk, swapRef i sortujPareRef: wspólny scenariusz użycia") {
    int x = 1;
    int y = 2;

    swapWsk(&x, &y);
    CHECK(x == 2);
    CHECK(y == 1);

    swapRef(x, y);
    CHECK(x == 1);
    CHECK(y == 2);

    swapRef(x, y);
    sortujPareRef(x, y);
    CHECK(x == 1);
    CHECK(y == 2);
}
