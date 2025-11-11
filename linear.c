#include<stdio.h>
int linearSearch(int arr[],int n,int key){
    for(int i=0;i<n;i++){
        if(arr[i]==key)
            return 1;
    }
    return 0;
}
int main(){
    int n,key,i;
    int roll[100];
    printf("Enter number of students:");
    scanf("%d",&n);
    printf("enter roll numbers of %d students:",n);
    for(int i=0;i<n;i++){
        scanf("%d",&roll[i]);
    }
    printf("enter roll number to search:");
    scanf("%d",&key);
    if(linearSearch(roll,n,key)){
        printf("student attended training program.");
    }
    else{
        printf("student can not attended training program.");
    }
    return 0;

}