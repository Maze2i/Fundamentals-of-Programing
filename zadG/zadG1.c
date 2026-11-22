#include <stdio.h>
#include <string.h>
#include <ctype.h>

int val_10(char a){
    if(isdigit(a)) return a-'0';
    else return a-'A'+10;
}
char val_q(int n,int q){
    if(n>=0 && n<=9) return '0'+n;
    else return 'A'+n-10;
}

void convert(){
    char number_p[61];
    int p,q;
    scanf("%d %d %s",&p,&q,number_p);
    if(number_p[0]=='0'){
        printf("%c\n",'0');
        return;
    }
    int size = strlen(number_p);
    /*z systemu p do 10*/
    long long number_10 = val_10(number_p[0]);
    for (int i=1;i<size;i++){
        number_10*=p;
        number_10+=val_10(number_p[i]);
    }
    /*z systemu 10 do q*/
    char number_q[500];
    int i=0;
    while(number_10>0){
       number_q[i++]=val_q(number_10%q,q);
       number_10/=q; 
    }
    number_q[i]=0;
    /*printing the final number*/
    size = strlen(number_q);
    for(int i=size-1;i>=0;i--){
        printf("%c",number_q[i]);
    }
    printf("\n");
    return;
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        char mode[20];
        scanf("%s",mode);
        if (strncmp(mode,"CONVERT",strlen(mode))==0) convert();
    }

    return 0;
}