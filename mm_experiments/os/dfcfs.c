#include<stdio.h>
#include<stdlib.h>

int fcfs(int req[] , int n , int ctk)
{
    int cur = ctk,tot_seek =0 ;
    printf("seek sequence: %d",ctk);

    for(int i = 0 ; i < n ; i++)
    {
        int seek = abs(cur - req[i]);
        tot_seek +=seek;
        printf("--> %d",req[i]);
        cur = req[i];
    }
    return tot_seek;
}

int main(){
    int ctk , n;
    printf("enter the current track: ");
    scanf("%d",&ctk);
    printf("enter the number of requests : ");
    scanf("%d" , &n);
    printf("enter the requests track:");
    int req[n] ; 
    for(int i = 0 ; i < n ; i++)
    {
        scanf("%d",&req[i]);
    }

    int tot_seek = fcfs(req , n , ctk);
    printf("total seek : %d",tot_seek);
    return 0;
}