#include <stdio.h>
#include <stdlib.h>

int main()
{
	int z;
	int length=10000001;	
	scanf("%d",&z);
	int* tab = malloc(length * sizeof(int));
	int* tab2 = malloc(length * sizeof(int));
	for(int i=0;i<length;i++)
	{
		tab[i]=1;
		tab2[i]=i;
	}
	tab[0]=0;
	tab[1]=0;
	for(int i=2;i*i<length;i++)
	{	
		if(tab[i]==1)
		{
			for(int j=i*i;j<length;j+=i)
			{
				if(tab[j]==1)
				{
					tab2[j]=i;
				}
				tab[j]=0;
			}
		}
	}
	int* sumy=malloc(length*sizeof(int));
	sumy[0]=0;
	for(int i=1;i<length;i++)
	{
		sumy[i]=sumy[i-1]+tab[i];
	}
	int a,b;
	for(int i=1;i<=z;i++)
	{
		scanf("%d %d",&a,&b);
		printf("%d %d %d\n",(sumy[b]-sumy[a-1]),tab2[a],tab2[b]);
	}
	free(tab);
	free(tab2);
	free(sumy);
	return 0;
}

