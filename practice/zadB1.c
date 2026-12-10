#include <stdio.h>

int tab[10000001];
int tab2[10000001];
int sumy[10000001];

int main(){
	//prep
	for(int i=1;i<10000001;i++){
		tab[i] = 1;
		tab2[i] = i;
	}
	tab[1] = 0;
	for(int i = 2;i*i<=10000001;i++){
		if(tab[i]){
			for(int j=i*i;j<10000001;j+=i){
				if(tab[j]) tab2[j] = j;
				tab[j] = 0;	
			}
		}
	}	
	for(int i=0;i<10000001;i++) sumy[i] = sumy[i-1] + tab[i];
	int z;
	scanf("%z",&z);
	int a,b;
	while(z--){
		scanf("%d %d",&a,&b);
		printf("%d %d %d\n",(sumy[b]-sumy[a]),tab2[b],tab2[a]);
	}
	return 0;
}
