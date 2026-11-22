#include <stdio.h>
int bin_search(unsigned int* tab,int len, int num){
	int left,right,middle;
	left = 0;
	right = len;
	while(left<right){
		middle=(left+right)/2;
		if(tab[middle] > num) right = middle;
		else if (tab[middle]<=num) left = middle + 1;
	}
	return (left+right)/2;
}
int main(){
    int z,k;
    scanf("%d",&z);
    while(z--){
	// geting the data
        scanf("%d", &k);      
        unsigned int kasztany[k];
        int prev=0;
        for(int i=0;i<k;i++){
            int dystans;
            scanf("%d",&dystans);
            kasztany[i]=prev+dystans;
            prev=kasztany[i];  
        }
		int q;
		scanf("%d",&q);
		while(q--){
			int a;
			scanf("%d",&a);
			printf("%d\n",bin_search(kasztany,sizeof(kasztany)/sizeof(*kasztany),a));
		}
    }      
	return 0;
} 