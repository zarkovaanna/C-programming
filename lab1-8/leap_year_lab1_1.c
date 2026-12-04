// akame__zarkova_anna
#include <stdio.h>

int main() 
{
	int day;
	printf("day?");
	scanf("%d", &day);
	if (day % 400 == 0) 
	{
		printf("YES");
	}
	else if (day % 100 == 0) 
	{
		printf("NO");
	}
	else if (day % 4 == 0) 
	{
		printf("YES");
	}
	else 
	{
		printf("NO");
	}
}
