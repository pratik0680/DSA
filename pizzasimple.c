#include <stdio.h>
#define N 5

int queue[N], front = -1, rear = -1;

void addJob(int job) {
    if (rear == N - 1)
        printf("Queue full\n");
    else {
        if (front == -1)
            front = 0;
        queue[++rear]=job;
        printf("Job %d added\n",job);
    }
}

void deleteJob() {
    if (front == -1 || front > rear)
        printf("Queue Empty\n");
    else
        printf("Job %d deleted\n", queue[front++]);
}

int main() {
    addJob(101);
    addJob(202);
    deleteJob();
    addJob(303);
    deleteJob();
    deleteJob(); 
    return 0;
}
