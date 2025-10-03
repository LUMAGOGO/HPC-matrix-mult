#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/wait.h>
#define DEFAULT_SIZE 20
#define MAX_VALUE 5

void printMatrix(int size, int matrix[size][size]);
void fillMatrixWithRandoms(int size, int matrix[size][size]);
void calculateMatrixCell(int size, int row, int col, int A[size][size], int B[size][size], int result[size][size]);
void matrixSegmentCalculation(int size, int pos, int amount, int A[size][size], int B[size][size], int result[size][size]);
void fork_multiplyMatrices(unsigned int processAmount, int size, int (*A)[size], int (*B)[size], int (*resultMatrix)[size]);

int main(int argc, char **argv){
    srand(time(NULL));
    struct timespec start, end;

    if (argc < 3){
        if(!atoi(argv[1]) || !atoi(argv[2])){
            printf("Invalid parameters");
            return 1;
        }
        printf("Two parameters size and process amount must be provided");
        return 1;
    }
    int matrixSize = atoi(argv[1]);
    int processAmount = atoi(argv[2]);
    
    size_t bytes = sizeof(int) * matrixSize * matrixSize;

    int (*matrixA)[matrixSize] = mmap(NULL, bytes, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_ANONYMOUS, -1, 0);
    int (*matrixB)[matrixSize] = mmap(NULL, bytes, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_ANONYMOUS, -1, 0);
    int (*result)[matrixSize] = mmap(NULL, bytes, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_ANONYMOUS, -1, 0);

    if(matrixA == MAP_FAILED || matrixB == MAP_FAILED || result == MAP_FAILED){
        printf("Error allocating shared memory\n");
        return 1;
    }

    fillMatrixWithRandoms(matrixSize, matrixA);
    fillMatrixWithRandoms(matrixSize, matrixB);

    clock_gettime(CLOCK_MONOTONIC, &start);
    fork_multiplyMatrices(processAmount,matrixSize, matrixA, matrixB, result);
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("%.6f,", elapsed);

    // printf("MATRIX A\n");
    // printMatrix(matrixSize, matrixA);
    // printf("MATRIX B\n");
    // printMatrix(matrixSize, matrixB);
    // printf("RESULT MATRIX\n");
    // printMatrix(matrixSize, result);

    munmap(matrixA, bytes);
    munmap(matrixB, bytes);
    munmap(result, bytes);
    return 0;
}

void fillMatrixWithRandoms(int size, int matrix[size][size]){
    for (int i = 0; i < size; i++)    
        for (int j = 0; j < size; j++)
            matrix[i][j] = rand() % MAX_VALUE;
}

void fork_multiplyMatrices(unsigned int processAmount, int size, int (*A)[size], int (*B)[size], int (*resultMatrix)[size]){

    unsigned int amount=(size*size)/processAmount;

    for(int i=0; i<processAmount; i++){
        unsigned int pos=i*amount;
        pid_t pid = fork();
        if(pid == 0){
            matrixSegmentCalculation(size, pos, amount, A, B, resultMatrix);
            _exit(0);
        }
    }

    for (int i=((int)((size*size)/processAmount))*processAmount; i<size*size; i++)
        calculateMatrixCell(size, (i)/size, (i)%size, A, B, resultMatrix);

    for(int i=0; i<processAmount; i++){
        wait(NULL);
    }
}

void matrixSegmentCalculation(int size, int pos, int amount, int A[size][size], int B[size][size], int result[size][size]){
    for(int i=0; i<amount; i++)
        calculateMatrixCell(size, (pos+i)/size, (pos+i)%size, A, B, result);
}

void calculateMatrixCell(int size, int row, int col, int A[size][size], int B[size][size], int result[size][size]){
    int c=0;
    for(int i=0; i<size; i++)
        c+=(A[row][i]*B[i][col]);
    result[row][col] = c;
}

void printMatrix(int size, int matrix[size][size]){
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            printf("%i ,", matrix[i][j]);
        }
        printf("\n");
    }
}
