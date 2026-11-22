#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef
struct word{
    char a[101];
    char b[101];
} word;

int compare_char(void* char1,void* char2){
    char a = *(char*)char1;
    char b = *(char*)char2;
    if(a==b) return 0;
    return (a>b ? 1 : -1);
}
int compare_word(void* word1, void* word2){
    word no1 = *(word*)word1;
    word no2 = *(word*)word2;
    return strcmp(no1.b,no2.b);
}

void insert_sort_char(char* T,int i){
    int prefix = 1;
    while(prefix<i){
        char swap = T[prefix];    
        int j=prefix;
        while(j>0&&compare_char(&T[j-1],&swap)>0){
            T[j]=T[j-1];
            j--;
        }
        T[j]=swap;
        prefix++;
    }
}

void insert_sort_word(word** T,int i){
    int prefix = 1;
    while(prefix<i){
        word* swap = (word*) T[prefix];    
        int j=prefix;
        while(j>0&&compare_word(T[j-1],swap)>0){
            T[j]=T[j-1];
            j--;
        }
        T[j]=swap;
        prefix++;
    }
}

void smoll(char* T,int n){
    for(int i=0;i<n;i++){
        if(T[i]>='A'&&T[i]<='Z'){
            T[i] = T[i] + ('a'-'A');
        }
    } 
    
}

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        int n;
        scanf("%d",&n);
        word slowa[n];
        /*tablica pointerow by nie musiec przeniosic structow w trakcie sortowania*/
        word* ptrs[n];
        for(int i=0;i<n;i++){
            scanf("%s",slowa[i].a);
            strcpy(slowa[i].b,slowa[i].a);
            int len = strlen(slowa[i].b);
            smoll(slowa[i].b,len);
            insert_sort_char(slowa[i].b,len);
            /*tablica pointerow dla sortowania */
            ptrs[i]=&slowa[i];
        }

        /*dane pobrane*/
        insert_sort_word(ptrs,n);
        /*
        for(int i=0;i<n;i++) printf("%d %s %s\n",i,slowa[i].a,slowa[i].b);
        */
        int indeksy[n];
        indeksy[0]=0;
        /*tablica indeksy zawiera indeksy na ktorych slowa z tablicy slowa zmienily sklad liter*/
        int index_number=1;
        for(int i=1;i<n;i++){
            if(strcmp(ptrs[i]->b,ptrs[i-1]->b)!=0){
                indeksy[index_number]=i;
                index_number++;
            }
        }
        indeksy[index_number]=n;

        /*tablica przedzialy bedzie zaweirac informacje w jakiej kolejnosci powinny byc wypisane przedzialy z tablicy indeksy*/
        int przedzialy[index_number];
        for(int i=0;i<index_number;i++) przedzialy[i]=i;
        
        /*sortowanie tablicy indeksy gdzie poszczegolny element w tej tablicy to ,,numer przedzialu,, gdzie informacjie o starcie owego przedzialu znajduja sie w tablicy przedzialy*/
        int prefix = 0;
        while(prefix<index_number){
            int min = prefix;
            for(int j=prefix;j<index_number;j++){
                if((indeksy[przedzialy[j]+1]-indeksy[przedzialy[j]])>indeksy[przedzialy[min]+1]-indeksy[przedzialy[min]]) min = j;
            }
            int swap = przedzialy[min];
            przedzialy[min] = przedzialy[prefix];
            przedzialy[prefix] = swap;
            prefix++;
        }
        
        /*iterujemy sie po tablicy przedzialy by sprawdzic ktore podciagi slow powinnismy wypisac w jakiej kilejnosci*/
        printf("%d\n",index_number);
        for(int i=0;i<index_number;i++){
            printf("%d ",indeksy[przedzialy[i]+1]-indeksy[przedzialy[i]]);
            for(int j=indeksy[przedzialy[i]];j<indeksy[przedzialy[i]+1];j++){
                printf("%s ",ptrs[j]->a);
            }
            printf("\n");
        }
    }
    return 0;
}