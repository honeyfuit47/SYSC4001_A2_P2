/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        cout << "fork failed\n";
        return 1;
    }

    if (pid == 0) {
        int v = 0;
        while (v >= -500) {
            cout << "[child] v = " << v << "\n";
            v--;
            usleep(200000);
        }
        cout << "[child] done\n";
        return 0;
    } else {
        wait(NULL);
        cout << "[parent] child finished, parent exits\n";
        return 0;
    }
}
