#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int queue[MAX];
int front=-1;
int rear=-1;

int isFull(){
    return (rear+1)%MAX==front;
}
int isEmpty(){
    return front==-1;
}

void enqueue(int job){
    if(isFull()){
        printf("\n----------QUEUE IS FULL----------\n");
        return;
    }
    if(front==-1){
        front=0;
    }
    rear=(rear+1)%MAX;
    queue[rear]=job;
    printf("\n Order %d is enqued \n",job);
}

int dequeue(){
    int job;
    if (isEmpty()){
        printf("\n-----QUEUE IS EMPTY-----\n");
        return -1;
    }
    job=queue[front];
    if(front==rear){
        front=-1;
        rear=-1;
    }else{
        front=(front+1)%MAX;
    }
    printf("\n ORDER %d is dequed \n",job);
    return job;
}

void displayorders(){
    int i;
    if (isEmpty()) {
        printf("\n Current Queue: [EMPTY]\n");
        return;
    }
    
    printf("\n Current Job Queue (Front -> Rear): ");   
    for (i = front; i != rear; i = (i + 1) %MAX) {
        printf("%d -> ", queue[i]);
    }
    printf("%d\n", queue[i]);

}

int main(){
    printf("\n PIZZA SHOP \n");
    printf("\n MAX ORDERS %d",MAX);
    enqueue(101);
    enqueue(102);
    enqueue(103);
    displayorders();
    dequeue();
    displayorders();
    return 0;
}