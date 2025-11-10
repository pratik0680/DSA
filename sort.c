#include<stdio.h>
void selectionSort(float arr[],int n){
    int i,j,min;
    float temp;
    for(int i=0;i<n-1;i++){
        min=i;
        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min])
                min=j;
        }
        temp=arr[i];
        arr[i]=arr[min];
        arr[min]=temp;
    }

}
void bubbleSort(float arr[],int n){
    int i,j;
    float temp;
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-1;j++){
            if(arr[j]>arr[j+1]){
                temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
}
void displayTopFive(float arr[],int n){
    int i;
    printf("\ntop five scorers:\n");
    for(int i=n-1;i>=n-5&&i>=0;i--){
        printf("%.2f\n",arr[i]);
    }
}
int main(){
    float marks[50];
    int n,choice,i;
    printf("enter number of students:");
    scanf("%d",&n);
    printf("enter percentage of given students:");
    for(int i=0;i<n;i++){
        scanf("%f",&marks[i]);
    }
    while(1){
        printf("select sorting algorithm:");
        printf("1.Selection Sort\n2.Bubble Sort\n3.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        
        if(choice==3){
            break;
        }
        else if(choice==1){
            selectionSort(marks,n);
        }
        else if(choice==2){
            bubbleSort(marks,n);
        }
        else{
            printf("invalid choice!!!");
        }
        displayTopFive(marks,n);       
    }
    return 0;
}