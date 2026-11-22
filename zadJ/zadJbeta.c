#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int M[512]; // memory of the PMC


typedef struct{
    const char *key;
    int value;
} key_value;

key_value comm_map[] = { //map of all the commands and their coresponding values
    {"NULL",0},
    {"STOP",1},
    {"LOAD",2},
    {"STORE",3},
    {"JUMP",4},
    {"JNEG",5},
    {"JZERO",6},
    {"ADD",8},
    {"SUB",9},
    {"SHL",10},
    {"SHR",11},
    {"AND",12},
    {"OR",13},
    {"NOT",14},
    {"XOR",15}
    
};
key_value add_map[] = { //map of all the possible addresing options and their coresponding values
    {".",0},
    {"@",1},
    {"*",2},
    {"+",3}
};

int decode(const char *str,const key_value *map,int map_len){
    for (int i=0;i<map_len;i++){
        if(strcmp(str,map[i].key)==0) return map[i].value;
    }
    return -1;
}

const char* encode(int num,const key_value *map,int map_len){
    for(int i=0;i<map_len;i++){
        if(num == map[i].value) return map[i].key; 
    }
    return NULL;
}

void update_state(int n,int ac){ // will decode all ints in the PMC memory and print them into state.txt where n is a helper number that will draw a litte > it the place were PC is pointing to 
    FILE* state = fopen("state.txt","w");
    if(state == NULL) return;
    fprintf(state,"AC: %d\n\n",ac);
    for(int i=0;i<512;i++){
        int IR = M[i];
        int sign = (IR>>15)&1; 
        int comm_int = (IR>>11)&( (1<<4)-1);
        int add_int = (IR>>9)&( (1<<2)-1);
        int digit = (sign == 0) ? (IR&((1<<9)-1)): -(IR&((1<<9)-1)); 
        const char *comm = encode(comm_int,comm_map,15);
        const char *add = encode(add_int,add_map,4);
        fprintf(state,"%d:%c%s %s %d\n",i,(i==n?'>':' '),comm,add,digit);
    }
    fclose(state);
}

void run(){
    int IR,AC,OP,PC;
    IR = 0;
    AC = 0;
    OP = 0;
    PC = 0;
    while(1){
        IR=M[PC];
        int sign = (IR>>15)&1;
        int comm_int = (IR>>11)&((1<<4)-1);
        int add_int = (IR>>9)&((1<<2)-1);
        int digit = (sign == 0) ? (IR&((1<<9)-1)) : -(IR&((1<<9)-1));
        update_state(PC,AC);
        switch(add_int){ // interpreting the addresing mode / intiger
            case 0:
                OP = digit;
                break;
            case 1:
                OP = (M[digit]>>15)==0 ? M[digit] : -( M[digit]&((1<<9)-1) );
                break;
            case 2:
                OP = (M[M[digit]]>>15)==0 ? M[M[digit]] : -( M[M[digit]]&((1<<9)-1) );
                break;
            case 3:
                OP = (M[AC+digit]>>15)==0 ? M[AC+digit] : -( M[AC+digit]&((1<<9)-1) );
                break;
        }
        switch (comm_int){ // interpreting the command mode / intiger
            case 0: //NULL
                break;
            case 1: //STOP
                return;
            case 2: //LOAD
                AC = OP;
                break;
            case 3: //STORE
                M[OP] = abs(AC);
                if(AC<0) M[OP] |= 1<<15;
                break;
            case 4: //JUMP
                PC = OP;
                continue;
            case 5: //JNEG
                if(AC<0){
                    PC = OP;
                    continue;
                }
                break;
            case 6: //JZERO
                if(AC==0) {
                    PC = OP;
                    continue;
                }
                break;
            case 7: //nothing
                break;
            case 8: //ADD
                AC += OP;
                break;
            case 9: //SUB
                AC -= OP;
                break;
            case 10: //SHL
                AC <<= OP;
                break;
            case 11: //SHR
                AC >>= OP;
                break;
            case 12: //AND
                AC &= OP;
                break;
            case 13: //OR
                AC |= OP;
                break;
            case 14: //NOT
                AC = ~AC;
                break;
            case 15: //XOR
                AC ^= OP;
                break;
        }
        PC++;
    }
}

int main(){
    update_state(0,0);
    int z;
    scanf("%d",&z);
    while(z--){
        for(int i=0;i<512;i++){
            M[i]=0;
        }
        int n,k;
        scanf("%d %d",&n,&k);
        for(int i=0;i<n;i++){
            int index;
            static char rest[300];
            scanf("%d: %[^\n]",&index,rest);
            if(rest[0]=='-' || isdigit(rest[0])){
                int code;
                sscanf(rest,"%d",&code);
                M[index]=abs(code);
                if (code<0) M[index] |= (1<<15);
            }
            else{
                static char comm[20];
                static char add[20];
                int number;
                sscanf(rest,"%s %s %d",comm,add,&number);
                int sign = number>=0 ? 0 : 1;
                int comm_int = decode(comm,comm_map,15);
                int add_int = decode(add,add_map,4);
                int value = abs(number);
                int code = (sign<<15) + (comm_int<<11) + (add_int<<9) + (value);
                M[index] = code;
            }
        }
        run();
        update_state(0,0);
        for(int i=0;i<k;i++){
            int where, what;
            scanf("%d",&where);
            what = (M[where]>>15) == 0 ? M[where] : -( (M[where])&((1<<9)-1) ); 
            printf("%d ",what);
        }
        printf("\n");
    }
    return 0;
}