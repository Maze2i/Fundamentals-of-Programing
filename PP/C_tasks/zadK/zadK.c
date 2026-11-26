#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int sum;
    int start;
    int len;
} info;

int pop(int* tab,int len){ // crude queue
    int ans = *tab;
    for(int i=0;i<len-1;i++){
        *(tab+i) = *(tab+i+1);
    }
    return ans;
}

int compare_info(void* x,void* y){
    info* a = (info*) x;
    info* b = (info*) y;
    if(a->len != b->len) return (a->len > b->len) ? 1 : 0;
    else if(a->sum != b-> sum) return (a->sum > b->sum) ? 1 : 0;
    else if(a->start > b->start) return 1;
    return 0;
}

void check_best(int* tab,int n,int k,int b,int d){ //n len of tab, k is the divisor, b the ammount of bad tiles, d the precision
    info curr = {0,0,0}, max = {0,0,0};
    int* bad_tiles;
    if(b>0) bad_tiles = calloc(b,sizeof(int));
    else bad_tiles = NULL;
    int bad_ammount = 0;
    for(int i=0;i<n;i++){
        int check = *(tab+i);
        if(check%k == 0){ //we can simply expand curr
            curr.len++;
            curr.sum+=check;
        }
        else if(b==0){ //no bad tiles allowed variant, important since bad_tiles is NULL
            if(compare_info(&curr,&max)){
                max = curr;
            }
            // updating curr to be ok
            curr.start = i+1;
            curr.sum = 0;
            curr.len = 0;
        }
        else if(bad_ammount<b){ //no divisibility but we can still accept more bad tiles
            curr.len++;
            curr.sum+=check;
            *(bad_tiles+bad_ammount) = i;
            bad_ammount++;
        }
        else{ //now we dont have divisibility and theres no more bad tiles we accept
            if(compare_info(&curr,&max)){
                max = curr;
            }
            int delete_from = curr.start;
            int delete_to = pop(bad_tiles,bad_ammount);
            *(bad_tiles+bad_ammount-1) = i;
            // updating curr to be ok
            curr.start = delete_to+1;
            curr.sum += check;
            curr.len++;
            for(int j=delete_from;j<=delete_to;j++) curr.sum -= *(tab+j);
            curr.len -= (delete_to - delete_from + 1);
        }
    }
    if(compare_info(&curr,&max)) max = curr;
    if(max.len==0){
        printf("NO\n");
        free(bad_tiles);
        return;
    }     
    double avg = (double) max.sum/max.len;
    printf("%d %.*f\n",max.len,d,avg);
    for(int i=max.start;i<max.len+max.start;i++){
        printf("%d ",*(tab+i));
    }
    printf("\n");
    free(bad_tiles);
    return;
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        int n,k,b,d;
        scanf("%d %d %d %d",&n,&k,&b,&d);
        int* tab = (int*) malloc(n * sizeof(int));
        for(int i=0;i<n;i++){
            scanf("%d",tab+i);
        }
        check_best(tab,n,k,b,d);
        free(tab);
    }
    return 0;
}