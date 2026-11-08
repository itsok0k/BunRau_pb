#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>


int* ciur_nou(int Max,int* mainTable) {

    for (int i=2; i<Max; i++) {
        mainTable[i-2] = i;
    }

    int multiple=0;
    int try_number=mainTable[0];
    int p=0;
    int y;
    int sqMax=sqrt(Max)+1;


    while (try_number <= sqMax) {
        //aceeasi chestie ca patratul sau sqrt
        multiple=0;
        y=2;


        while (multiple <= Max) {
            multiple=try_number*y;

            mainTable[multiple-2]=-1;
            y=y+1;
            multiple=try_number*y;
        }

        p=p+1;
        while (mainTable[p] == -1) {
            p=p+1;
        }


        try_number = mainTable[p];

    }
    return mainTable;
}



int* exercise_1(int *main_input, int array_length, int *ptresult, int Max) {


        if (Max%2!=0) {
            Max=Max+1;
        }

        int* mainTable=malloc(sizeof(int)*(Max-1));
        *ptresult=2;

        ciur_nou(Max, mainTable); // change mainTable name if uncommented up

        /*for (int i=0; i<Max-1; i++) {
            if (mainTable[i]!=-1) {
                printf("Element: %d\n",mainTable[i]);
            }

        }*/



        for (int i=0; i<array_length; i++) {
            if (mainTable[(main_input[i]-2)] > *ptresult) {
                *ptresult=mainTable[(main_input[i]-2)];
            }
        }


        free(mainTable);
        return ptresult;
    }



int biggest(int* main_input, int array_length) {
    int Max=2;

    for (int i=0; i<array_length; i++) {
        if (main_input[i] > Max) {
            Max = main_input[i];

        }
    }

    return Max;
}



int* exercise_2(int *main_input, int array_length, int* ptresult, const int MaxNr) {

    long long int x=0;
    long long int ixj;
    long int sum;
    long long int* sum_div=calloc(MaxNr,sizeof(long long int));
    //printf("\n%lld\n",*sum_div+2);
    if (sum_div == NULL) {
        printf("Eroare la alocare memorie!\n");
        exit(1);
    }
    printf("array length %d\n",array_length);

    int sq=sqrt(MaxNr);
    //printf("Mergem pana la  %d\n",sq);
    for (int i=1; i<=MaxNr; i++) {
        for (int j=1; j<=MaxNr; j++) {
            ixj=i*j;

            if (ixj>MaxNr) {
                break;
            }
            if (i==j) {
                sum_div[ixj]=sum_div[ixj]+i*i;
            }
            if (j<i) {    // aici
                sum_div[ixj]=sum_div[ixj]+i*i+j*j;
                //if (ixj==5949) printf("f");
            }

            //if (ixj==5949) printf("Pentru 5949 divizorii sunt %d %d\n", i,j);

            // printf("sum_div:%lld\n",sum_div[i*j]);
            // printf("i*j %d\n",i*j);
            // printf("j %d\n",j);

        }
    }

   *ptresult = 0;
    for (int p=0; p<array_length; p++) {
        x=sum_div[main_input[p]];
        sum=0;
        while (x!=0) {
            sum=sum+x%10;
            x=x/10;
        }
        //printf("Numarul %d are suma patratelor divizorilor %lld si suma cifrelor divizorilor este %ld\n",main_input[p], sum_div[main_input[p]], sum);
        if (sum%2==0) {
            *ptresult=*ptresult+1;
        }
    }

    free(sum_div);
    return ptresult;
}



int* exercise_3(int *main_input, int array_length, int* ptresult) {
    int check_bad_array = 0;
    *ptresult = 0;

    for (int i = 0; i < array_length; i++) {
        int check_nr = main_input[i];
        long long div_sum = 0;
        int try_divide = 1;
        int final_sum = 0;

        while (try_divide * try_divide <= check_nr) {
            if (check_nr % try_divide == 0) {
                div_sum = div_sum + (long long)try_divide * try_divide;

                if (try_divide * try_divide != check_nr) {
                    int match = check_nr / try_divide;
                    div_sum = div_sum + (long long)match * match;
                }
            }
            try_divide += 1;
        }

        while (div_sum != 0) {
            final_sum = final_sum + div_sum % 10;
            div_sum = div_sum / 10;
        }

        if (final_sum % 2 != 0) {
            check_bad_array += 1;
        }
        else {
            if (check_bad_array > *ptresult) {
                *ptresult = check_bad_array;
            }
            check_bad_array = 0;
        }
    }


    if (check_bad_array > *ptresult) {
        *ptresult = check_bad_array;
    }

    return ptresult;
}



int main() {
    clock_t start = clock();

    int exercise_number;
    int array_length;
    const unsigned int MaxNr=1000000;

    const char file_in[]="bunrau.in";//change to "bunrau.in" for pbinfo ..//
    const char file_out[]="bunrau.out";


    int* ptresult = malloc(sizeof(int));


    FILE *bunrau_in = fopen(file_in, "r");
    if (bunrau_in == NULL) {
        printf("file %s not found\n", file_in);
        exit(-1);
    }

    FILE *bunrau_out = fopen(file_out, "w");
    if (bunrau_out == NULL) {
        printf("file %s not found\n", file_out);
        exit(-1);
    }

    int r=fscanf(bunrau_in, "%d", &exercise_number);
    r=fscanf(bunrau_in, "%d", &array_length);

    int *main_input = malloc(sizeof(int) * array_length);


    for (int i = 0; i < array_length; i++) {

        r=fscanf(bunrau_in, "%d", &main_input[i]);

    }

    int Max=biggest(main_input, array_length);

    switch (exercise_number) {
        case 1:
            ptresult = exercise_1(main_input, array_length, ptresult,Max);
            break;
        case 2:
            ptresult = exercise_2(main_input, array_length, ptresult, MaxNr);
            break;
        case 3:
            ptresult = exercise_3(main_input, array_length, ptresult);
            break;
        default:
            return -1;
    }

    fprintf(bunrau_out, "%d", *ptresult);

    fclose(bunrau_in);
    fclose(bunrau_out);

    free(ptresult);
    free(main_input);

    clock_t stop = clock();

    float duration =(stop - start) ;
    printf("\nmiliseconds taken: %f",duration);

    return 0;
}

