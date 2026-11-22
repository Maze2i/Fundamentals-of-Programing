#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int size;
    int *tab;
} chain;

int bin_search(int* tab,int len, int num){
	int left,right,middle;
	left = 0;
	right = len;
	while(left<right){
		middle=(left+right)/2;
		if(tab[middle] > num) right = middle;
		else left = middle + 1;
	}
	return (left+right)/2;
}

void solve(int* ref,chain* small,int* shifts,int size_big){
    int prefix = -1; //where in the big chain are we???
    for(int j=0;j<small->size;j++){
        if(prefix>=size_big) break;
        int curr_num = *((small->tab)+j);
        int ammount_of_num = *(shifts+curr_num) - *(shifts+curr_num-1);
        if(ammount_of_num==0){
            printf("NO\n");
            return;
        }
        int* start_of_num_arr = ref+*(shifts+curr_num-1);
        int place_in_ref = bin_search(start_of_num_arr,ammount_of_num,prefix);
        if(place_in_ref>=ammount_of_num){
            printf("NO\n");
            return;
        }
        int new_prefix = *(ref+place_in_ref+*(shifts+curr_num-1));
        if(new_prefix<=prefix){
            printf("NO\n");
            return;
        }
        prefix = new_prefix;
    }
    if(prefix>=size_big){
        printf("NO\n");
        return;
    }
    else{
        printf("YES\n");
        return;
    }
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        chain big; //the main big chain
        scanf("%d",&(big.size));
        big.tab = (int*) malloc(big.size*sizeof(int)); //remember to free!
        for(int i=0;i<big.size;i++){
            scanf("%d",(big.tab)+i);
            //if(*((big.tab)+i)>max) max = *((big.tab)+i);
        }
        int* ammounts = (int*) calloc(1000001,sizeof(int)); //remember to free!
        for(int i=0;i<big.size;i++){
            *(ammounts+*((big.tab)+i)) +=1; // doing the count sort thing
        }
        int* shifts = (int*) calloc(1000001, sizeof(int)); //remember to free!
        *shifts = 0;
        for(int i=1;i<1000001;i++){
            *(shifts+i) = *(shifts+i-1)+*(ammounts+i-1);
        }

        free(ammounts);

        int* ref = (int*) malloc(big.size* sizeof(int)); //remember to free!
        for(int i=0;i<big.size;i++){
            int num_to_check = *((big.tab)+i);
            int place_to_add =  *(shifts+num_to_check);
            *(ref+place_to_add) = i;
            *(shifts+num_to_check)+=1;
        }

        free(big.tab);

        int n; // number of little chains
        scanf("%d",&n);
        chain small; 
        for(int i=0;i<n;i++){
            scanf("%d",&(small.size));
            small.tab = (int*) malloc(small.size * sizeof(int)); //remember to free!
            for(int j=0;j<small.size;j++){
                scanf("%d",((small.tab)+j));
            }
            solve(ref,&small,shifts,big.size); // running the solving program
            free(small.tab);
        }
        free(ref);
        free(shifts);
    }
    return 0;
}
