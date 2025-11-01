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
    }
    if (pid == 0) {
        execl("./process2_Q2", "process2_Q2", (char*)NULL);
        cout << "exec failed\n";
        return 1;
    } else {
        int cycle = 0;
        while (1) {
            cout << "[process1] cycle " << cycle;
            if (cycle % 3 == 0) cout << "  <- multiple of 3";
            cout << "\n";
            cycle++;
            usleep(250000);
        }
    }
}
