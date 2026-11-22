#include <stdio.h>

void select_sort(int* T,int i){
    int prefix = 0;
    while(prefix<i){
        int min = prefix;
        for(int j=prefix;j<i;j++){
            if(T[j]<T[min]) min = j;
        }
        int swap = T[min];
        T[min] = T[prefix];
        T[prefix] = swap;
        prefix++;
    }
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
        select_sort(tab,n);    
        /*wypisanie tablicy*/
        for(int i=0;i<n;i++) printf("%d ",tab[i]);
        printf("\n");
        /*przeszkuanie czy istnieja liczby spełniające wymogi zadania*/
        search(tab,n);
    }
    return 0;
}