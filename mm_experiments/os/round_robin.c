#include<stdio.h>

#define max 100
typedef struct{
    int name;
    int at;
    int bt;
    int rt;
    int status;
    int ct;
    int wt;
    int tat;
}process;

process queue[max];

int front = 0 , rear = -1;

int isempty(){
    return front > rear;
}

void enqueue(process processes)
{
    if(rear < max - 1 )
    {
        queue[++rear] = processes;
    }
    else
    {
        printf("queue is full\n");
    }
}

process dequeue()
{
    if(!isempty()){
        return queue[front++];
    }
    process dummy ={-1,-1,-1,-1,-1,-1,-1,-1};
    return dummy;
}

void sat(process processes[] , int n)
{
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            if (processes[i].at > processes[j].at) 
            {
                process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}


void rr(process processes[] , int n ,int quantum)
{
    int current_time = 0 , completed =0 ;
    float t_wt = 0 , t_tat = 0;
    sat(processes , n);
    enqueue(processes[0]);
    processes[0].status = 1;
    if(current_time < processes[0].at)
    {
        current_time = processes[0].at;
    }

    while(completed < n )
    {
        if(!isempty())
        {
            process currentprocess = dequeue();
            int et = (currentprocess.rt < quantum)?currentprocess.rt:quantum;
            currentprocess.rt -= et;
            current_time +=et;
            for(int i = 0 ; i < n ; i++)
            {
                if(processes[i].at <= current_time && processes[i].status != 1) 
                {
                    enqueue(processes[i]);
                    processes[i].status = 1;
                }
            }
            printf("%-5d |  P%d\n", current_time, currentprocess.name);
            if(currentprocess.rt <= 0)
            {
                completed++;
                for (int i = 0 ; i < n ; i++)
                {
                    if(processes[i].name == currentprocess.name)
                    {
                        processes[i].ct = current_time;
                        break;
                    }
                }
            }
            else
            {
                currentprocess.status = 1;
                enqueue(currentprocess);
            }
        }
        else{
            current_time++;
        }
    }
    printf("Process  Arrival  Burst  Completion  Turnaround  Waiting\n");
    for(int i = 0 ; i < n ; i++)
    {
        processes[i].tat = processes[i].ct - processes[i].at;
        processes[i].wt = processes[i].tat - processes[i].bt;
        printf("P%-7d %-8d %-6d %-11d %-11d %-7d\n", processes[i].name, processes[i].at, processes[i].bt, processes[i].ct, processes[i].tat, processes[i].wt);
        t_wt += processes[i].wt;
        t_tat += processes[i].tat;
    }
    printf("Average Waiting Time     = %.2f\n", t_wt / n);
    printf("Average Turnaround Time  = %.2f\n", t_tat / n);
}

int main() {
    process processes[] = {
        {1, 5, 5, 5, 0, -1, -1, 0},
        {2, 4, 6, 6, 0, -1, -1, 0},
        {3, 3, 7, 7, 0, -1, -1, 0},
        {4, 1, 9, 9, 0, -1, -1, 0},
        {5, 2, 2, 2, 0, -1, -1, 0},
        {6, 6, 3, 3, 0, -1, -1, 0}
    };
    int n = sizeof(processes) / sizeof(processes[0]);
    int quantum = 3;
    rr(processes, n, quantum);
    return 0;
}

