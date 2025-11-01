/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
using namespace std;

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        cout << "fork failed\n";
        return 1;
    } else if (pid == 0) {
        int c = 0;
        while (1) {
            cout << "[child] count = " << c << "\n";
            c++;
            usleep(300000);
        }
    } else {
        int p = 0;
        while (1) {
            cout << "[parent] count = " << p << "\n";
            p++;
            usleep(300000);
        }
    }
}
