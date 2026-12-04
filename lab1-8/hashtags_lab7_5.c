// akame__zarkova_anna
#include <stdio.h>

int main(void)
{
    char post[] = "#s #f#today #coding in c #strings #arrayss";
    char divided[10][20] = {0};

    int i = 0, str = 0, s = 0;
    while (post[i] != '\0') {
        if (post[i] == ' ' || post[i] == '#') {
            if (s > 0) {
                divided[str][s] = '\0';
                str++; s = 0;
            }
            if (post[i] == '#') {
                if (s < 19) divided[str][s++] = '#';
            }
            i++;
        } else {
            if (s < 19) divided[str][s++] = post[i];
            i++;}}

    if (s > 0) {
        divided[str][s] = '\0';
        str++;
    }

    int total = 0;
    for (int k = 0; k < str; k++) {
        if (divided[k][0] == '#') {
            printf("%s\n", divided[k]);
            total++;
        }
    }
    printf("%d\n", total);
    return 0;
}