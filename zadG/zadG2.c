#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>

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


void write(){
    long long r,x;
    scanf("%lld %lld",&r,&x);
    long long lower = -((long long)1<<(r-1));
    long long upper = ((long long)1<<(r-1)) -1;
    if(r==64){
        lower = LLONG_MIN;
        upper = LLONG_MAX;
    }
    if(x<lower || x>upper) {
        printf("ERROR\n");
        return;
    }
    /* jesli x dodatnie*/
    unsigned long long t;
    if(x>=0){
        t=x;
    }
    /*x ujemne*/
    if(x<0){
        unsigned long long same_jedynki = ((unsigned long long)1<<r) - 1;
        if (r==64) same_jedynki=ULLONG_MAX;
        t = (same_jedynki + x) + 1;
    }
    /*converting to base 2*/
    char number_2[500];
    int i=0;
    while(t>0){
        number_2[i++]=val_q(t%2,2);
        t/=2; 
    }
    /*filling with zeros*/
    while(i<r){
        number_2[i++]='0';
    }
    number_2[i]=0;
    int size = strlen(number_2);
    for(int i=size-1;i>=0;i--){
        printf("%c",number_2[i]);
    }
    printf("\n");
    return;
}

void read(){
    char rejestr[500];
    scanf("%s",rejestr);
    int size = strlen(rejestr);
    /*changing str to int*/
    unsigned long long number_10 = val_10(rejestr[0]);
    for (int i=1;i<size;i++){
        number_10*=2;
        number_10+=val_10(rejestr[i]);
    }
    unsigned long long same_jedynki= (((unsigned long long)1)<<size)-1;
    if (size==64) same_jedynki=ULLONG_MAX;
    if(rejestr[0]=='0') printf("%lld\n",number_10);
    if(rejestr[0]=='1') printf("%lld\n",-(same_jedynki-number_10+1));
    return;
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        char mode[20];
        scanf("%s",mode);
        if (strcmp(mode,"CONVERT")==0) convert();
        if (strcmp(mode,"WRITE")==0) write();
        if (strcmp(mode,"READ")==0) read();
    }

    return 0;
}