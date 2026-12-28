#include "swap_utils.h"

using namespace std;

void sortujPareRef(int& mniejszy, int& wiekszy) {
    if (mniejszy > wiekszy) {
        swapRef(mniejszy, wiekszy);
    }
}
