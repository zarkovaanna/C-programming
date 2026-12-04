// akame__zarkova_anna
#include <stdio.h>

int main() 
{
	char c;
	float t = 0;

	printf("Input temperature: ");
	scanf("%f%1c", &t, &c);
	if (c == 'c') 
	{
		printf("Ouput temperature: %f", t*1.8+32);
	}
	else if (c == 'f')
	{
		printf("Ouput temperature: %f", (t-32)/1.8);
	}
}