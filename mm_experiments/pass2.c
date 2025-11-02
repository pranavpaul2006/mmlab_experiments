#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main()
{
    int start,length,temp;
    char addr[10] , label[15] ,opcode[15] ,operand[30] ;
    char optab_opcode[15] ,optab_value[15] ;
    char symtab_label[15], symtab_addr[15];
    FILE *inter ,*symtab,*optab,*len ,*asml ,*objc;

    inter = fopen("intermediate.txt","r");
    symtab = fopen("symtab.txt","r");
    optab = fopen("optab.txt" , "r");
    len = fopen("length.txt","r");
    asml = fopen("assemblylisting.txt","w");
    objc = fopen("objectcode.txt","w");

    if(!inter ||!symtab ||!optab || !len || !asml ||!objc)
    {
        printf("error opening the file ");
        return 1;
    }

    fscanf(len , "%X" ,&length);
    fscanf(inter ,"%s %s %s %s" , addr , label ,opcode ,operand);

    if(strcmp(opcode,"START") == 0)
    {
        start = (int)strtol(operand,NULL,16);
        fprintf(objc,"H^%-6s^%06X^%06X\n",label,start ,length);
        fprintf(asml,"%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n","~",label,opcode,operand,"~");
        fscanf(inter ,"%s %s %s %s" , addr , label ,opcode ,operand);
    }
    else{
        start = 0;
    }

    fprintf(objc,"T^%06X^%X^",start,length);
    while(strcmp(opcode,"END") != 0)
    {
        int found = 0;
        rewind(optab);
        while(fscanf(optab,"%s %s",optab_opcode , optab_value) != EOF){
            if(strcmp(opcode ,optab_opcode) == 0)
            {
                found = 1;
                int sym_found = 0;
                rewind(symtab);
                while(fscanf(symtab,"%s %s",symtab_label , symtab_addr) != EOF){
                    if(strcmp(symtab_label , operand) == 0)
                    {
                        fprintf(objc , "%s%s^", optab_value,symtab_addr);
                        fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n",addr , label,opcode,operand,strcat(strcpy(optab_value,optab_value) ,symtab_addr));
                        sym_found = 1;
                        break;
                    }
                }

                if(!sym_found){
                    fprintf(objc , "%s0000^",optab_value);
                    fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n",addr , label,opcode,operand,strcat(strcpy(optab_value,optab_value) ,"0000"));
                }
                break;
            }
        }

        if(!found){
            if(strcmp(opcode,"WORD") == 0){
                temp = atoi(operand);
                fprintf(objc,"%06X^",temp);
                fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\t%06x\n",addr , label,opcode,operand,temp);
            }
            else if (strcmp(opcode,"BYTE") == 0 )
            {
                if(operand[0] == 'C'){
                    for(int i = 2 ; i < strlen(operand) - 1 ; i++)
                    {
                        fprintf(objc,"%02X",operand[i]);
                    }
                    fprintf(objc,"^");
                    fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\t%s\n",addr , label,opcode,operand,operand);
                }
                else if(operand[0] == 'X'){
                    for(int i = 2 ; i < strlen(operand) - 1 ; i++)
                    {
                        fprintf(objc,"%c",operand[i]);
                    }
                    fprintf(objc,"^");
                    fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\t%s\n",addr , label,opcode,operand,operand);
                }
            }
            else{
                fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\n",addr , label,opcode,operand);
            }
        }

        fscanf(inter ,"%s %s %s %s" , addr , label ,opcode ,operand);
    }

    fprintf(asml , "%-6s\t%-6s\t%-6s\t%-6s\n","~" , label,opcode,operand ,"~");
    fprintf(objc,"\nE^%06X\n" ,start);
    fclose(optab);
    fclose(symtab);
    fclose(len);
    fclose(inter);
    fclose(asml);
    fclose(objc);
    
    printf("pass2 completed successfully");
    return 0;
}