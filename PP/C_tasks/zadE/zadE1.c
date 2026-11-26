#include <stdio.h>

void bubble_sort(int* T,int i){
    while(i--){
        int did_swap = 0;
        for(int j=0;j<i;j++){
            if(T[j]>T[j+1]){
                did_swap=1;
                int temp = T[j];
                T[j]=T[j+1];
                T[j+1]=temp;
            }
        }
        if(did_swap==0) return;
    }
    return;
}

void search(int* tab,int n){
    int i,j,k;
    for(i=0;i<n;i++){
        j=i;
        k=n-1;
        while(j<=k){
            if(tab[i]+tab[j]+tab[k]>0) k--;
            else if(tab[i]+tab[j]+tab[k]<0) j++;
            else if(tab[i]+tab[j]+tab[k]==0){
                printf("YES %d %d %d\n",i,j,k);
                return;
            }
        }
    }
    printf("NO\n");
    return;
}
int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        int n;
        scanf("%d",&n);
        int tab[n];
        for(int i=0;i<n;i++){
            scanf("%d",&tab[i]);
        }
        /*sortowanie*/
        bubble_sort(tab,n);    
        /*wypisanie tablicy*/
        for(int i=0;i<n;i++) printf("%d ",tab[i]);
        printf("\n");
        /*przeszkuanie czy istnieja liczby spełniające wymogi zadania*/
        search(tab,n);
    }
    return 0;
}