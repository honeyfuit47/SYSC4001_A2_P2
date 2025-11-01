/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
using namespace std;

int main() {
    key_t shm_key = ftok("shmfile", 65);
    int shmid = shmget(shm_key, 2 * sizeof(int), 0666);
    int *shared = (int*)shmat(shmid, NULL, 0);

    key_t sem_key = ftok("semfile", 75);
    int semid = semget(sem_key, 1, 0666);

    int myCounter = 0;
    while (1) {
        sembuf down = {0, -1, 0};
        semop(semid, &down, 1);
        if (shared[1] > 100)
            cout << "[P2] myCounter=" << myCounter << "  shared=" << shared[1] << "\n";
        sembuf up = {0, +1, 0};
        semop(semid, &up, 1);
        myCounter--;
        usleep(300000);
        if (shared[1] > 500) break;
    }
    shmdt(shared);
    cout << "[P2] finished\n";
    return 0;
}
