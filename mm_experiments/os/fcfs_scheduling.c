#include <stdio.h>

typedef struct{
    int p_id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
}process;

void fcfs_scheduling(process p[] , int  n){
    int current_time = 0;
    float t_tat =0 , t_wt = 0;
    for(int i = 0; i < n-1 ; i++)
    {
        for(int j = i+1 ; j < n ; j++)
        {
            if(p[i].at > p[j].at)
            {
                process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    for(int i = 0; i< n;i++)
    {
        if(current_time < p[i].at)
        {
            current_time = p[i].at;
        }
        p[i].ct = current_time + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        current_time = p[i].ct;
        t_wt +=p[i].wt;
        t_tat += p[i].tat;
    }
    printf("%-15s%-15s%-15s%-20s%-15s%-15s\n","process_id","arrival_time","burst_time","completion_time","waiting_time","turnaroundtime");
    for(int i = 0 ; i < n;i++)
    {
            printf("%-15d%-15d%-15d%-20d%-15d%-15d\n",p[i].p_id , p[i].at,p[i].bt,p[i].ct,p[i].wt,p[i].tat);
    }
    printf("avg waiting time : %.2f\n",t_wt/n);
    printf("avg turnaroundtime : %.2f\n",t_tat/n);
}

int main(){
    process processes[]={
        {1,0,5},
        {2,1,3},
        {3,4,7},
        {4,10,5}
    };
    int n = sizeof(processes)/sizeof(processes[0]);
    fcfs_scheduling(processes , n);
    return 0 ; 
}