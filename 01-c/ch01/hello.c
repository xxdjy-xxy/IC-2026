#include <stdio.h>

int main(void)
{
    int m,sum,x,j;
      
      
    while( scanf("%d",&m)==1){
          
        sum=0;
        j=0; 
        while(j<m){
              
        scanf("%d",&x);
        sum=x+sum;
        j++;
          
        }
        printf("%d",sum);
    }
    return 0;
}
