/*
    Author: Tomas Alvarez
    creatino date: 2025,31,9
*/
#include <iostream>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
using namespace std;

int main() {
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 2 * sizeof(int), 0666 | IPC_CREAT);
    int *shared = (int*)shmat(shmid, NULL, 0);

    shared[0] = 3;
    shared[1] = 0;

    pid_t pid = fork();
    if (pid < 0) { cout << "fork failed\n"; return 1; }

    if (pid == 0) {
        execl("./Q4_p2", "Q4_p2", (char*)NULL);
        cout << "exec failed\n";
        return 1;
    } else {
        int c = 0;
        while (1) {
            shared[1] = c;
            if (c % shared[0] == 0)
                cout << "[P1] " << c << " is multiple of " << shared[0] << "\n";
            c++;
            usleep(200000);
            if (shared[1] > 500) break;
        }
        wait(NULL);
        shmdt(shared);
        shmctl(shmid, IPC_RMID, NULL);
        cout << "[P1] finished\n";
        return 0;
    }
}
