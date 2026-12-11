#include <stdio.h>
#include <string.h>

char wholeFile[500][15][51];
char justing[15];
int colLen[15];
int ammountRows=0,ammountCols=0;
FILE* input_csv;
FILE* output_out;

void determineColumnSpecs(char* typing){
    for(int i=0;i<ammountCols;i++){
        justing[i] = 'l';
        colLen[i] = 10;
    }
    if(strcmp(typing,"default")!=0){
        char *pointerArg2 = strtok(typing,",");
        int colNum,colSize;
        char justType;
        while(pointerArg2){
            sscanf(pointerArg2,"%d:%c%d",&colNum,&justType,&colSize);
            colLen[colNum-1] = colSize;
            justing[colNum-1] = justType;
            pointerArg2 = strtok(NULL,",");
        }
    }
    for(int i=0;i<ammountCols;i++){
        int best =0,curr=0;
        for(int j=0;j<ammountRows;j++){
            curr = strlen(wholeFile[j][i]);
            best = best > ++curr ? best : curr;
        }
        colLen[i] = (colLen[i] > best ? colLen[i] : best); 
    }
    return;
}
void readTheFile(){
    char buffer[1024];
    char *pointerBuffer;
    while(fgets(buffer,1024,input_csv)){
        ammountCols=0;
        buffer[strcspn(buffer,"\n\r")] = 0;
        pointerBuffer = strtok(buffer,";");
        while(pointerBuffer){
            strcpy(wholeFile[ammountRows][ammountCols++],pointerBuffer);
            pointerBuffer = strtok(NULL,";");
        }
        ammountRows++;
    }
    return;
}
void formatedPrint(int col, int row){
    char colType = justing[col];
    if (colType=='l') fprintf(output_out,"%-*s",colLen[col],wholeFile[row][col]);
    if (colType=='r') fprintf(output_out,"%*s",colLen[col],wholeFile[row][col]);
    if (colType=='c') {
        int eleLen = strlen(wholeFile[row][col]);
        int remBlanks = colLen[col] - eleLen;
        int left = remBlanks/2;
        int right = remBlanks - left;
        fprintf(output_out,"%*s",left,"");
        fprintf(output_out,"%s",wholeFile[row][col]);
        fprintf(output_out,"%-*s",right,"");
    }
    return;
}
void outputFile(){
    for(int i=0;i<ammountCols;i++){
        formatedPrint(i,0);
    }
    fprintf(output_out,"\n");
    int rowLen=0;
    for(int i=0;i<ammountCols;i++) rowLen+=colLen[i];
    for(int i=0;i<rowLen;i++) fprintf(output_out,"-");
    fprintf(output_out,"\n");
    for(int i=1;i<ammountRows;i++){
        for(int j=0;j<ammountCols;j++){
            formatedPrint(j,i);
        }
        if(i+1<ammountRows) fprintf(output_out,"\n");
    }
}
int main(int argc,char* argv[]){
    input_csv = fopen(argv[1],"r");
    output_out = fopen(argv[2],"w");

    readTheFile();
    determineColumnSpecs(argv[3]);
    outputFile();

    fclose(output_out);
    fclose(input_csv);
    return 0;
}