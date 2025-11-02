#include<stdio.h>
#include<limits.h>

typedef struct{
    int p_id;
    int at;
    int bt;
    int prt;
    int ct;
    int tat;
    int wt;
    int is_completed;
}process;

void sort_by_at(process p[] , int n)
{
    for(int i = 0;  i < n-1;i++)
    {
        for(int j = i+1 ; j<n ;j++)
        {
            if(p[i].at > p[j].at )
            {
                process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
                
            }
        }
    }
}

void priority(process p[] , int n)
{
    int current_time = 0,completed =0;
    float t_wt = 0, t_tat = 0;
    sort_by_at(p , n);
    while(completed<n)
    {
        int highestpriority_index = -1;
        int highestpriority = INT_MAX;
        for(int i = 0 ; i<n;i++)
        {
            if(p[i].at <= current_time && p[i].is_completed ==0)
            {
                if(p[i].prt < highestpriority)
                {
                    highestpriority = p[i].prt;
                    highestpriority_index = i;
                }
            }
        }

        if(highestpriority_index == -1)
        {
            current_time++;
        }
        else{
            process *p1 = &p[highestpriority_index];
            p1->ct = current_time + p1->bt;
            p1->tat = p1->ct - p1->at;
            p1->wt = p1->tat - p1->bt;
            current_time = p1->ct;
            p1->is_completed = 1;
            completed++;
            t_wt += p1->wt;
            t_tat +=p1->tat;
        }

    }
    printf("\nProcess\tAT\tBT\tPT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) 
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].p_id,
               p[i].at,
               p[i].bt,
               p[i].prt,
               p[i].ct,
               p[i].tat,
               p[i].wt);
    }
    printf("\nAverage Waiting Time: %.2f\n", t_wt / n);
    printf("Average Turnaround Time: %.2f\n", t_tat / n);
}

int main()
{
    process processes[] = {
        {1, 0, 4, 1, 0, 0, 0, 0},
        {2, 0, 2, 2, 0, 0, 0, 0},
        {3, 6, 7, 1, 0, 0, 0, 0},
        {4, 11, 2, 2, 0, 0, 0, 0},
        {5, 12, 4, 3, 0, 0, 0, 0}
    };
    int n = sizeof(processes)/sizeof(processes[0]);
    priority(processes , n);
    return 0;
}