#include<stdio.h>
#include<stdlib.h>


int calcdiff(int req , int cur , int *tsptr)
{
    int seek = abs(cur - req);
    (*tsptr) += seek;
    return req;
}


int scan(int req[] , int n,int ctk , int mv){
    int cur = ctk , tot_seek = 0;

    printf("seek sequence: %d",cur);

    for(int i = 0 ;i < n-1;i++)
    {
        for(int j = 0 ; j < n-i-1 ; j++)
        {
            if(req[j] > req[j+1])
            {
                int temp = req[j];
                req[j] = req[j+1];
                req[j+1] = temp;
            }
        }
    }


    int p = 0 ;
    while ( p < n && req[p] < cur){
        p++;
    }

    if(mv == 1)
    {
        for(int i = p ; i <  n; i++){
            cur = calcdiff(req[i] , cur , &tot_seek);
            printf( " --> %d",cur);
        }

        cur = calcdiff(199,cur,&tot_seek);
        printf( " --> 199");
        cur = calcdiff(0,cur,&tot_seek);
        printf( " --> 0");

        for(int i = 0 ; i < p; i++){
            cur = calcdiff(req[i] , cur , &tot_seek);
            printf( " --> %d",cur);
        }
    }

    if(mv == 0)
    {
        for(int i = p-1 ; i >= 0; i--){
            cur = calcdiff(req[i] , cur , &tot_seek);
            printf( " --> %d",cur);
        }
        
        cur = calcdiff(0,cur,&tot_seek);
        printf( " --> 0");
        cur = calcdiff(199,cur,&tot_seek);
        printf( " --> 199");

        for(int i = n-1 ; i >= p ; i--){
            cur = calcdiff(req[i] , cur , &tot_seek);
            printf( " --> %d",cur);
        } 

    }
    return tot_seek;
}



int main(){
    int ctk , n,mv;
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
    printf("enter the direction move right(1) and left(0)?: ");
    scanf("%d",&mv);


    int tot_seek = scan(req , n , ctk , mv);
    printf("total seek : %d",tot_seek);
    return 0;
}