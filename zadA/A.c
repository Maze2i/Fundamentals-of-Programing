#include <stdio.h>

int main()
{
	int z;
	scanf("%d",&z);
	for(int i=0;i<z;i++)
	{
		int isprime = 1;	
		int num;
		scanf("%d",&num);
		for(int j=2;j*j<=num;j++)
		{
			if(num%j==0)
			{
				isprime = 0;
				printf("%d is composite\n",num);
				break;
			}
		}
		if(isprime==1)
		{
			printf("%d is prime\n",num);
		}
	}
	return 0;
}

