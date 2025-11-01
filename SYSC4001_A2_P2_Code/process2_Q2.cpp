/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
using namespace std;

int main() {
    int x = 0;
    while (1) {
        cout << "[process2] cycle " << x;
        if (x % 3 == 0) cout << "  <- multiple of 3";
        cout << "\n";
        x--;
        usleep(250000);
    }
}
