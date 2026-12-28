#pragma once

#include <stdexcept>

using namespace std;

// Zamienia wartości dwóch zmiennych różnych typów (np. int, double, char, string)
// przekazanych przez wskaźnik.
// Jeśli a == nullptr lub b == nullptr -> wyjątek invalid_argument.
// Jeśli obie zmienne to ten sam obiekt (a == b) -> brak zmian.
template <typename T>
void swapWsk(T* a, T* b){
    if(a == nullptr || b == nullptr) {
        throw invalid_argument("Wskaznik przekazany do swapWsk nie moze byc nullptr");
    }

    if(a == b){
        return;
    }

    T tmp = *a;
    *a = *b;
    *b = tmp;
}

// Zamienia wartości dwóch zmiennych różnych typów (np. int, double, char, string)
// przekazanych przez referencję.
// Jeśli obie referencje wskazują tę samą zmienną (&a == &b) -> brak zmian.
template <typename T>
void swapRef(T& a, T& b) {
    if(&a == &b){
        return;
    }

    T tmp = a;
    a = b;
    b = tmp;
}

// Porządkuje dwie zmienne typu int rosnąco przez referencję:
// po wywołaniu zachodzi warunek mniejszy <= wiekszy.
void sortujPareRef(int& mniejszy, int& wiekszy);
