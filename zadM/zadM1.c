#include <stdio.h>
#include <stdlib.h>

typedef struct{
    short int x;
    short int y;
    char name[11];
} hobbit;

int hobbit_cmp(void* a,void* b){
    hobbit* x = (hobbit *) a;
    hobbit* y = (hobbit *) b;
    if(x->x > y->x) return 1;
    else if(x->x < y->x) return -1;
    else return 0;
}

int distance_river(hobbit* a, hobbit* b){
    return (abs(a->y) + abs(b->y) + abs(a->x - b->x));
}

void solve(hobbit* houses, int n){
    hobbit* prev = houses;
    int best_dist = distance_river(houses+1,houses);
    hobbit* best_left = houses;
    hobbit* best_right = houses+1;
    for(int i=2;i<n;i++){
        int dist1 = distance_river(houses+i,prev);
        int dist2 = distance_river(houses+i,houses+i-1);
        if(dist1<dist2){
            if(dist1<best_dist){
                best_dist = dist1;
                best_left = prev;
                best_right = houses+i;
            }
        }
        else{
            if(dist2<best_dist){
                best_dist = dist2;
                best_left = houses+i-1;
                best_right = houses+i;
            }
            prev = houses+i-1;
        }
    }
    printf("%d\n",best_dist);
    printf("%s %s\n",best_left->name,best_right->name);
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        int n;
        scanf("%d",&n);
        hobbit houses[n];
        for(int i=0;i<n;i++){
            scanf("%hd %hd %s",&(houses[i].x),&(houses[i].y),houses[i].name);
        }
        qsort((void*) houses,n,sizeof(hobbit), (__compar_fn_t) hobbit_cmp);
        solve(houses,n);
    }

    return 0;
}