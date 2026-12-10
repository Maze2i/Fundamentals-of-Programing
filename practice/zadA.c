#include <stdio.h>

int main(){
	int z;
	scanf("%d",&z);
	while(z--){
		int num;
		int isprime=1;
		scanf("%d",&num);
		for(int i=2;i*i<num;i++){
			if(num%i == 0){
				printf("%d is composite\n",num);
				isprime = 0;
				break;
			}
		}
		if(isprime) printf("%d is prime\n",num);
	}
	return 0;
}
