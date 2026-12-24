/* 调试练习：嵌套循环 */
#include <stdio.h>

int main(void)
{
 int n,m,sum,x,i,j;
    
   scanf("%d",&n);
    
   i=0;
    
   while(i<n){
        
       scanf("%d",&m);
       j=0;
       sum=0;
       while(j<m){
            
           scanf("%d",&x);
           sum=sum+x;
           j++;
            
       }
       if(i<=n-1&&i>n-2){
       printf("%d",sum);
       }else{
           printf("%d\n",sum);
       }
       i++;
   }  

    return 0;
}