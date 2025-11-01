/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
using namespace std;

int main() {
    key_t shm_key = ftok("shmfile", 65);
    int shmid = shmget(shm_key, 2 * sizeof(int), 0666 | IPC_CREAT);
    int *shared = (int*)shmat(shmid, NULL, 0);

    key_t sem_key = ftok("semfile", 75);
    int semid = semget(sem_key, 1, 0666 | IPC_CREAT);
    semctl(semid, 0, SETVAL, 1);

    shared[0] = 3;
    shared[1] = 0;

    pid_t pid = fork();
    if (pid == 0) {
        execl("./Q5_p2", "Q5_p2", (char*)NULL);
        cout << "exec failed\n";
        return 1;
    } else {
        int c = 0;
        while (1) {
            sembuf down = {0, -1, 0};
            semop(semid, &down, 1);
            shared[1] = c;
            if (c % shared[0] == 0)
                cout << "[P1] " << c << " is multiple of " << shared[0] << "\n";
            sembuf up = {0, +1, 0};
            semop(semid, &up, 1);
            c++;
            usleep(200000);
            if (shared[1] > 500) break;
        }
        wait(NULL);
        shmdt(shared);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        cout << "[P1] finished\n";
        return 0;
    }
}
