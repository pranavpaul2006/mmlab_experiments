#include<stdio.h>

#define max_pages 100
#define max_frames 10



void printframe(int frame[] , int frames)
{
    printf("frame: ");
    for(int  j = 0 ; j < frames ; ++j)
    {
        if(frame[j] != -1 )
        {
            printf("%d ",frame[j]);
        }
        else
        {
            printf("_ ");
        }  
    }
    printf("\n");
}

int findOP(int time[] , int frames)
{
    int j , max = time[0] ,pos = 0;
    for(j = 1 ; j < frames ; ++j)
    {
        if(time[j] > max)
        {
            max = time[j];
            pos = j;
        }
    }
    return pos;
}

int findtime(int pages[] , int page , int n , int frames, int counter)
{
    for(int i = counter ; i < n ; ++i){
        if(pages[i] == page)
        {
            return i+1;
        }
    }
    return n + 1;

}


void fcfs(int pages[] , int n , int frames)
{
    int counter =0 ,time[max_frames] , frame[max_frames];
    int i , j , pos , pagefaults=0 , flag1 , flag2 ;

    for(j = 0 ; j< frames;++j)
    {
        frame[j] = -1;
    }
    for(i = 0; i< n ; ++i)
    {
        flag1 = flag2 = 0;
        for(int j = 0; j< frames; ++j)
        {
            if(frame[j] == pages[i])
            {
                counter++;
                time[j] = findtime(pages , pages[i] , n , frames,counter);
                flag1 =flag2 = 1;
                break;
            }
        }
        if(!flag1)
        {
            for(j = 0 ; j < frames ; ++j )
            {
                if(frame[j] == -1)
                {
                    counter++;
                    pagefaults++;
                    frame[j] = pages[i];
                    time[j] = findtime(pages , pages[i] , n , frames,counter);;
                    flag2 = 1;
                    break;
                }
            }
        }
        if(!flag2)
        {
            pos = findOP(time , frames);
            counter++;
            pagefaults++;
            frame[pos] = pages[i];
            time[pos] = findtime(pages , pages[i] , n , frames,counter);
        }
        if(!flag1)
        {
            printframe(frame,frames);
        }
        else{
            printf("page hit...\n");
        }
    }

    printf("Total page fault is : %d\n" ,pagefaults);

}

int main(){

    int pages[max_pages],n,frames;
    printf("enter the number of pages: ");
    scanf("%d",&n);
    printf("enter the page string: ");
    for(int i = 0 ; i < n; i++)
    {
        scanf("%d" , &pages[i]);
    }

    printf("enter the number of frames: ");
    scanf("%d" ,&frames);
    fcfs(pages , n ,frames);
    return 0;
}