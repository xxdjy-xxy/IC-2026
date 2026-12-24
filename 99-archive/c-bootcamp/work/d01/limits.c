/* Day 2 - limits
 *
 * build & run:  tools\build.bat work\d01\limits.c
 *
 * Rules:
 *   - ASCII only (no Chinese in source: it breaks Dev-C++ 5.11 and the console)
 *   - must compile with zero warnings under -Wall -Wextra
 */

#include <stdio.h>
#include <limits.h>

int main(void)
{
	int x=INT_MAX;
	x=x+1 ;
    printf("CHAR_MIN  = %d\n", CHAR_MIN);
    printf("CHAR_MAX  = %d\n", CHAR_MAX);
    printf("INT_MIN   = %d\n", INT_MIN);
    printf("INT_MAX+1 = %d\n", x);//有符号溢出是 UB，不能依赖 -2147483648。
    printf("INT_MAX   =%d\n",INT_MAX);
    printf("UINT_MAX  = %u\n", UINT_MAX);
    printf("-1 < 0U = %d\n", -1 < 0U);-1 //被转成 4294967295U，所以是假。
    printf("5/9  =%d\n",5/9);//两个整数相除，向零截断。
    printf("5.0/9=%.3f\n",5.0/9);
    unsigned u=0;
    u=u-1;
    printf("0U-1=%u\n",u);//无符号按 2的32次方回绕 

    return 0;
}
