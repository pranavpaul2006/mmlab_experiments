#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(){
    char label[15],opcode[15],operand[30];
    char optab_opcode[15] , optab_value[15];
    int locctr,start,length;
    FILE *inp ,*inter,*symtab,*optab,*len;
    
    inp = fopen("input.txt","r");
    inter = fopen("intermediate.txt","w");
    symtab = fopen("symtab.txt","w");
    optab = fopen("optab.txt" ,"r");
    len = fopen("length.txt","w");

    if(!inp || !inter || !symtab || !optab)
    {
        printf("error opening files");
        return 1;
    }

    fscanf(inp ,"%s %s %s" ,label , opcode ,operand);

    if(strcmp(opcode , "START") == 0){
        locctr = (int)strtol(operand,NULL,16);
        start = locctr;
        fprintf(inter,"%-8x%-8s%-8s%s\n",locctr ,label,opcode,operand);
        fscanf(inp ,"%s %s %s" ,label , opcode ,operand);
    }
    else{
        start =0;
        locctr = 0;
    }


    while(strcmp(opcode,"END") != 0){
        if(strcmp(label,"~") != 0){
            fprintf(symtab,"%-8s%x\n" ,label,locctr);
        }
        fprintf(inter,"%-8x%-8s%-8s%s\n",locctr ,label,opcode,operand);
        rewind(optab);
        int found =0;
        while(fscanf(optab,"%s %s",optab_opcode ,optab_value) == 2)
        {
            if(strcmp(opcode,optab_opcode) == 0)
            {
                locctr += 3;
                found =1;
                break;
            }
        }
        if(!found){
            if(strcmp(opcode,"WORD") == 0)
            {
                locctr += 3;
            }
            else if(strcmp(opcode,"RESW") == 0)
            {
                locctr +=3*atoi(operand);
            }
            else if(strcmp(opcode,"RESB") == 0)
            {
                locctr += atoi(operand);
            }
            else if(strcmp(opcode,"BYTE") == 0)
            {
                if(operand[0] == 'C')
                {
                    locctr += strlen(operand) - 3;
                }
                else if(operand[0] == 'X')
                {
                    locctr += (strlen(operand) - 3)/2;
                }
            }
        }

        fscanf(inp ,"%s %s %s" ,label , opcode ,operand);

    }

    fprintf(inter,"%-8x%-8s%-8s%s\n",locctr ,label,opcode,operand);
    length = locctr - start;

    printf("the length of the program is : %x" , length);
    fprintf(len,"%x\n",length);

    fclose(len);
    fclose(symtab);
    fclose(optab);
    fclose(inp);
    fclose(inter);

    return 0;

}