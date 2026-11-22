#include <stdio.h>
#include <stdlib.h>

int main()
{
	int z;
	int length=8*1000000+1;	
	scanf("%d",&z);
	int* tab = malloc(length * sizeof(int));
	for(int i=0;i<length;i++)
	{
		tab[i]=1;
	}
	for(int i=2;i<length;i++)
	{	
		for(int j=i;j<length;j+=i)
		{
			tab[j]+=i;
		}

	}
	int n;
	for(int i=1;i<=z;i++)
	{
		scanf("%d",&n);
		printf("%d\n",tab[n]);
	}
	free(tab);
	return 0;
}

