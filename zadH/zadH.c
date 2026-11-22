#include <stdio.h>
#include <string.h>

int main(){
    int z;
    scanf("%d",&z);
    while(z--){
        char mode[20];
        scanf("%s",mode);
        if(!strcmp(mode,"MULTIPLY")){
            /*getting the data*/
            int a,b;
            scanf("%d %d",&a,&b);
            int tab1[a][b];
            for(int i=0;i<a;i++){
                for(int j=0;j<b;j++){
                    scanf("%d",&tab1[i][j]);
                }
            }
            int x,y;
            scanf("%d %d",&x,&y);
            int tab2[x][y];
            for(int i=0;i<x;i++){
                for(int j=0;j<y;j++){
                    scanf("%d",&tab2[i][j]);
                }
            }
            /*can we multiply?*/
            if(b!=x){
                printf("ERROR MULTIPLY\n");
                continue;
            } 
            /*multiplying*/
            int tab3[a][y]={};
            for(int i=0;i<a;i++){
                for(int k=0;k<b;k++){
                    for(int j=0;j<y;j++){
                        tab3[i][j]+=tab1[i][k]*tab2[k][j];
                        tab3[i][j]%=1000;
                    }

                }
            }
            /*printing the answer*/
            for(int i=0;i<a;i++){
                for(int j=0;j<y;j++){
                    printf("%03d ",tab3[i][j]);
                }
                printf("\n");
            }
        } 
        else if(!strcmp(mode,"POWER")){
            /*getting the data*/
            int power;
            scanf("%d",&power);
            int a,b;
            scanf("%d %d",&a,&b);
            int tab1[a][b];
            for(int i=0;i<a;i++){
                for(int j=0;j<b;j++){
                    scanf("%d",&tab1[i][j]);
                }
            }
            /*can we power?*/
            if(a!=b){
                printf("ERROR POWER\n");
                continue;
            }
            /*identity matrix*/
            int tab2[a][a]={};
            for(int i=0;i<a;i++){
                tab2[i][i]=1;
            }
            while(power>0){
                int tab3[a][a]={};
                if(power%2){
                    for(int i=0;i<a;i++){
                        for(int k=0;k<a;k++){
                            for(int j=0;j<a;j++){
                                tab3[i][j]+=tab1[i][k]*tab2[k][j];
                                tab3[i][j]%=1000;
                            }
                        }
                    }
                    for(int i=0;i<a;i++){
                        for(int j=0;j<a;j++){
                            tab2[i][j]=tab3[i][j];
                        }
                    }
                }
                for(int i=0;i<a;i++){
                    for(int j=0;j<a;j++){
                        tab3[i][j]=tab1[i][j];
                        tab1[i][j]=0;
                    }
                }
                for(int i=0;i<a;i++){
                    for(int k=0;k<a;k++){
                        for(int j=0;j<a;j++){
                            tab1[i][j]+=tab3[i][k]*tab3[k][j];
                            tab1[i][j]%=1000;
                        }
                    }
                }
                power/=2;
            }
            /*pringig the ans*/
            for(int i=0;i<a;i++){
                for(int j=0;j<a;j++){
                    printf("%03d ",tab2[i][j]);
                }
                printf("\n");
            }
        }
    }

    return 0;
}