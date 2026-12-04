// akame__zarkova_anna
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main() {
    int n = 10, max = -32768, index = 0;
    long long e = 0;
    int iq_packed[n];
    srand(time(NULL));

    for (int i = 0; i < n; i += 2) {
        iq_packed[i] = -32768 + rand() % (32767 + 32768 + 1);
        iq_packed[i+1] = -32768 + rand() % (32767 + 32768 + 1);
        
        printf("iq_packed[%d] = %d + j*(%d)\n", i, iq_packed[i], iq_packed[i+1]);
        
        // Накопление энергии сигнала
        e += (long long)iq_packed[i] * iq_packed[i] + (long long)iq_packed[i+1] * iq_packed[i+1];
        
        if (iq_packed[i] > max) {
            max = iq_packed[i];
            index = i;
        }
    }
    
    printf("Total Energy (e) = %lld\n", e);
    printf("max_re = %d, index = %d\n", max, index);

    return 0;
}