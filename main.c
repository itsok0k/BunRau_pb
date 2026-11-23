#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


int* ciur_nou(int Max,int* mainTable) {
    int i;
    for (i=0; i<=Max; i++) {
        mainTable[i] = i+2;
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

        int* mainTable=malloc(sizeof(int)*(Max+1));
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

    unsigned long long int x=0;
    unsigned long long int ixj;
    unsigned long long int sum;
    unsigned long long int i,j;
    unsigned long long int* sum_div=calloc(MaxNr+1,sizeof(long long int));
    //printf("\n%lld\n",*sum_div+2);
    if (sum_div == NULL) {
        printf("Eroare la alocare memorie!\n");
        exit(1);
    }
    printf("array length %d\n",array_length);

    int sq=sqrt(MaxNr);
    printf("Mergem pana la  %d\n",MaxNr);
    for (i=1; i<=MaxNr; i++) {
        for (j=1; j<=MaxNr; j++) {
            ixj=i*j;
            ////////////////printf("%d %d\n", i,j);

            if (ixj>MaxNr) {
                break;
            }
            if (i==j) {
                sum_div[ixj]=sum_div[ixj]+i*i;
                ///printf("Pentru %d divizorii sunt %d %d\n", ixj, i,j);
            }
            if (j<i) {    // regula pri care facem suma doar divizorilor unici, eliminand duplicatii
                sum_div[ixj]=sum_div[ixj]+i*i+j*j;
                //if (ixj==5949) printf("f");
            }

            ///if (ixj==5949) printf("Pentru 5949 divizorii sunt %d %d\n", i,j);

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
        //printf("Numarul %d are suma patratelor divizorilor %llu si suma cifrelor divizorilor este %lu\n",main_input[p], sum_div[main_input[p]], sum);
        //printf("%llu",sum_div[547593]);

        //printf("\n%llu",sum_div[1000000]);

        //printf("\n%d",main_input[p]);

        if (sum%2==0) {
            *ptresult=*ptresult+1;
        }
    }

    free(sum_div);
    return ptresult;
}



int* exercise_3(int *main_input, int array_length, int* ptresult,const int MaxNr) {
    unsigned long long int x=0;
    unsigned long long int ixj;
    unsigned long long int sum;
    unsigned long long int i,j;
    unsigned long long int* sum_div=calloc(MaxNr+1,sizeof(long long int));
    //printf("\n%lld\n",*sum_div+2);
    if (sum_div == NULL) {
        printf("Eroare la alocare memorie!\n");
        exit(1);
    }
    printf("array length %d\n",array_length);

    int sq=sqrt(MaxNr);
    printf("Mergem pana la  %d\n",MaxNr);
    for (i=1; i<=MaxNr; i++) {
        for (j=1; j<=MaxNr; j++) {
            ixj=i*j;
            ////////////////printf("%d %d\n", i,j);

            if (ixj>MaxNr) {
                break;
            }
            if (i==j) {
                sum_div[ixj]=sum_div[ixj]+i*i;
                ///printf("Pentru %d divizorii sunt %d %d\n", ixj, i,j);
            }
            if (j<i) {    // regula pri care facem suma doar divizorilor unici, eliminand duplicatii
                sum_div[ixj]=sum_div[ixj]+i*i+j*j;
                //if (ixj==5949) printf("f");
            }

            ///if (ixj==5949) printf("Pentru 5949 divizorii sunt %d %d\n", i,j);

            // printf("sum_div:%lld\n",sum_div[i*j]);
            // printf("i*j %d\n",i*j);
            // printf("j %d\n",j);

        }
    }

    *ptresult = 0;
    int maxResult=0;
    for (int p=0; p<array_length; p++) {
        x=sum_div[main_input[p]];
        sum=0;
        while (x!=0) {
            sum=sum+x%10;
            x=x/10;
        }
        //printf("Numarul %d are suma patratelor divizorilor %llu si suma cifrelor divizorilor este %lu\n",main_input[p], sum_div[main_input[p]], sum);
        //printf("%llu",sum_div[547593]);

        //printf("\n%llu",sum_div[1000000]);

        //printf("\n%d",main_input[p]);

        if (sum%2!=0) {
            maxResult=maxResult+1;
            if (maxResult>*ptresult) {
                *ptresult=maxResult;
            }

        }
        else {
            if (maxResult>*ptresult) {
                *ptresult=maxResult;

                printf("ptresult:%d\n",*ptresult);
            }
            maxResult=0;
        }
    }

    free(sum_div);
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



    switch (exercise_number) {
        case 1:
            int Max=biggest(main_input, array_length);
            ptresult = exercise_1(main_input, array_length, ptresult, Max);
            break;
        case 2:
            ptresult = exercise_2(main_input, array_length, ptresult, MaxNr);
            break;
        case 3:
            ptresult = exercise_3(main_input, array_length, ptresult,MaxNr);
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

    float duration = (float)(stop - start) / CLOCKS_PER_SEC * 1000.0f;
    printf("\nmiliseconds taken: %.3f \n", duration);

    return 0;
}