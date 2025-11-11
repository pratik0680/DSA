#include<stdio.h>
int binarySearch(int arr[],int n,int key){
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
    int key,n,i;
    int roll[100];
    printf("enter number of students:");
    scanf("%d",&n);
    printf("enter roll number of %d students:",n);
    for(int i=0;i<n;i++){
        scanf("%d",&roll[i]);
    }
    printf("enter roll number to search:\n");
    scanf("%d",&key);
    if(binarySearch(roll,n,key)){
        printf("student attended training program.");
    }
    else{
        printf("student can not attended training program.");
    }
    return 0;
}

