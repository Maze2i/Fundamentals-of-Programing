#include <stdio.h>

void insert_sort(int* T,int i){
    int prefix = 1;
    while(prefix<i){
        int swap = T[prefix];    
        int j=prefix;
        while(j>0&&T[j-1]>swap){
            T[j]=T[j-1];
            j--;
        }
        T[j]=swap;
        prefix++;
    }
}

void search(int* tab,int n){
    int i,j,k;
    if(tab[0]>0){
        printf("NO\n");
        return;
    } 
    if(tab[n-1]<0){
        printf("NO\n");
        return;
    } 
    for(i=0;i<n;i++){
        j=i;
        k=n-1;
        while(j<=k){
            int number = tab[i]+tab[j]+tab[k];
            if(number>0) k--;
            else if(number<0) j++;
            else if(number==0){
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
        insert_sort(tab,n);    
        /*wypisanie tablicy*/
        for(int i=0;i<n;i++) printf("%d ",tab[i]);
        printf("\n");
        /*przeszkuanie czy istnieja liczby spełniające wymogi zadania*/
        search(tab,n);
    }
    return 0;
}