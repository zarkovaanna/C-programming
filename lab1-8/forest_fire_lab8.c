// akame__zarkova_anna
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

// подаем в argv: размер поля n; количество тиков; направление ветра.
// 2 массива с кадрами

void print_frame(char** matrix, int n){

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%c ", matrix[i][j]);
        }
        printf("\n"); // в конце строки - перевод на новую
    }
}

static double now_s(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

void copy_frame(char** current, char** last,int n){
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            last[i][j] = current[i][j];
        }
    }
}


void arson(char** current, char** last, int n, char direction){
    
    int broil = 0;
    int burned = 0;
    for (int i = 1; i < n-1; i++)
    {
        for (int j = 1; j < n-1; j++)
        {
            char state[] = {'T', 't'};
            
            if (last[i][j] == 't') 
            {
                current[i][j] = ' ';
                burned += 1;
                for (int k = -1; k < 2; k += 2)
                {
                    for (int w = -1; w < 2; w += 2)
                    {
                        int r = rand()%2;
                        if (last[i-k][j-w] == 'T'){current[i-k][j-w] = state[r]; broil += r;}
                    }
                }
                char stat[] = {'t', 't', 't', 't', 't', 't', 't', 't', 't', 'T'};
                int r = rand()%10;

                switch (direction) {
                    case 'w':
                        if (last[i-1][j] == 'T'){current[i-1][j] = stat[r]; broil += (r < 8 ? 1 : 0);}
                        break;
                    case 'd':
                        if (last[i][j+1] == 'T'){current[i][j+1] = stat[r]; broil += (r < 8 ? 1 : 0);}
                        break;
                    case 's':
                        if (last[i+1][j] == 'T'){current[i+1][j] = stat[r]; broil += (r < 8 ? 1 : 0);}
                        break;
                    case 'a':
                        if (last[i][j-1] == 'T'){current[i][j-1] = stat[r]; broil += (r < 8 ? 1 : 0);}
                        break;
                    }
            }
        }
    }

    printf("горит: %d сгорело: %d\n", broil, burned);
}


char** creation_first_frame(int n){
    srand(time(NULL));
    char state[] = {'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 'T', 't', ' ', '~'};
    
    char** arr = (char**)malloc(n * sizeof(char*));
    if (arr == NULL) {printf("malloc3");}
    for (int i = 0; i<n; i++) 
    {
        arr[i] = malloc(n * sizeof(**arr));
        if (arr[i] == NULL) {printf("malloc4");}
        
        for (int j = 0; j<n; j++) 
        {
            if (i == 0 || i == n-1 || j == 0 || j == n-1) 
            {
                arr[i][j] = '~';
            }
            else
            {
                arr[i][j] = state[rand()%17];
            }
        }
    }


    return arr;
}


int main(int argc, char *argv[]) {
    int n = atoi(argv[1]);
    int tick = atoi(argv[2]);
    char direction = argv[3][0];
    char** current = creation_first_frame(n);
    
    char** last = (char**)malloc(n * sizeof(char*));
    if (last == NULL) { printf("malloc1");}
    for (int i = 0; i < n; i++) 
    {
        last[i] = malloc(n * sizeof(**last));
        if (last[i] == NULL) { printf("malloc2");}
    }
    copy_frame(current, last, n);
    
    for (int i = 0; i<tick; i++) {
        printf("\033[H\033[J");
        printf("тик: %d ", i+1);
        double t0 = now_s(); // начало отрисовки
        arson(current, last, n, direction); //1 кадр отрисовывается моя функция        
        double dt = now_s() - t0; // сколько заняло

        print_frame(current, n);
        printf("%lf %lf\n", t0, dt);
        fflush(stdout);
        copy_frame(current, last, n);
        
        usleep(150000);

    }
}
