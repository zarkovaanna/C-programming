// akame__zarkova_anna
#include <stdio.h>

int main() {
    int price[15] = {100, 102, 105, 103, 98, 96, 99, 104, 110, 108,
112, 118, 115, 111, 117};
    int max = price[0], min = price[0], ind_x = 0, ind_n = 0, total = 0, total_max = 0;
    for (int i = 1; i < 15; i++) 
    {
        if (price[i] > max) 
        {
            max = price[i];
            ind_x = i;
        }
        if (price[i] < min) 
        {
            min = price[i];
            ind_n = i;
        }

        if (price[i] > price[i-1]) 
        {
            total += 1;
        }
        else 
        {
            if (total > total_max) 
            {
                total_max = total;
            }
            total = 0;
        }
    }
    printf("Максимум: %d — на %d день\nМинимум: %d — на %d день\nСамый длинный период роста: %d\n", max, ind_x+1, min, ind_n+1, total_max+1);
}