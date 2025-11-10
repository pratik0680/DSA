#include<stdio.h>
int linearSearch(int arr[],int n,int key){
    for(int i=0;i<n;i++){
        if(arr[i]==key)
          return 1;
    }
    return 0;    
}
int binarySearch(int arr[], int n, int key){
    int low=0,high=n-1,mid;
    while(low<=high){
        mid=(low+high)/2;
        if(arr[mid]==key){
            return 1;
        }
        else if(arr[mid]<key){
            low=mid+1;
        }
        else{
            high=mid-1;
        }
    }
    return 0;
}
int main(){
    int choice,n,key,i;
    int roll[100];

    while(1){
        printf("\nmenu:\n");
        printf("1.linearsearch(unsorted)\n");
        printf("2.binarysearch(sorted)\n");
        printf("3.exit\n");
        printf("Enter your choice:\n");
        scanf("%d",&choice);
        if(choice==3)
            break;
        printf("enter number of students:");
        scanf("%d",&n);
        printf("enter %d roll numbers:",n);
        for(int i=0;i<n;i++){
            scanf("%d",&roll[i]);
        }
        printf("enter roll number to search:");
        scanf("%d",&key);
        if(choice==1){
            if(linearSearch(roll,n,key)){
                printf("student attended the training program.");               
            }
            else{
                printf("student did not attended training program.");
            }

        }
        else if(choice==2){
            if(binarySearch(roll,n,key)){
                printf("student attended the training program.");
            }
            else{
                printf("student did not attended training program.");
            }
        }
        else{
            printf("invalid choice.");
        }
    }
    return 0;
}
