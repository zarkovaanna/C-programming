// akame__zarkova_anna
#include <stdio.h>

int count_unit(int a){
	int count = 0;
	int m = 1;
	for (int i = 0; i < 32; i++){
		if ((a & m) == 1){
			count += 1;}
		a = a >> 1;}
	return count;
	}

int count_zero(int a){
        int count = 0;
        int m = 1;
        for (int i = 0; i < 32; i++){
                if ((a & m) == 0){
                        count += 1;
		}
                a = a >> 1;
	}
        return count;
	}

int main() {
	int a = 65535;
	printf("zero = %d\n",  count_zero(a));
	printf("unit = %d\n", count_unit(a));
}