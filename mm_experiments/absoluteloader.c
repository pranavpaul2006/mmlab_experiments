#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int main(){
    FILE *fp1,*fp2;
    int i , j ,hexaddr ;
    char line[50] , addr[10] ;

    fp1 = fopen("inputabsolute.txt" , "r");

    do{
        fscanf(fp1,"%s",line);
        if(line[0] == 'T'){
            for(i=1,j=0;i <=6;i++ ,j++)
            {
                addr[j] = line[i];
            }
            addr[j] = '\0';

            fp2 =fopen("text.txt" , "r+");
            fprintf(fp2,"%s",addr);
            rewind(fp2);
            fscanf(fp2,"%X",&hexaddr);
            fclose(fp2);

            i=9;
            while(line[i] != '\0')
            {
                printf("%X\t%c%c\n",hexaddr,line[i],line[i+1]);
                hexaddr +=1;
                i+=2;
            }

        }
    }while(!feof(fp1));
    fclose(fp1);

    return 0;
}