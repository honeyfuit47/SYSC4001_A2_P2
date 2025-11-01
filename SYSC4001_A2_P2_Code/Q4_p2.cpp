/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
using namespace std;

int main() {
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 2 * sizeof(int), 0666);
    int *shared = (int*)shmat(shmid, NULL, 0);

    while (1) {
        if (shared[1] > 100)
            cout << "[P2] shared counter = " << shared[1] << "\n";
        usleep(300000);
        if (shared[1] > 500) break;
    }

    shmdt(shared);
    cout << "[P2] finished\n";
    return 0;
}
