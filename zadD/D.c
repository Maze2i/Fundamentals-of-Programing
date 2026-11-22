#include <stdio.h>
double bin_search(int a,double precision){
	double l,s,r;
    l = 0;
    r = a;
	while(r-l>precision){
		s=(l+r)/2;
        double f=s*s*s-s*s+s-a;
		if(f> 0) r = s; 
		else if (f<=0) l = s; 
	}
	return (l+r)/2;
}
int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        int a;
        scanf("%d",&a);
        double answer = bin_search(a,1e-10);
        int ans_int = (int) (answer+1e-7);
        printf("%.10lf %d %d\n",answer,ans_int,ans_int*ans_int*ans_int - ans_int*ans_int + ans_int == a ? ans_int : ans_int + 1);
    }
    return 0;
}