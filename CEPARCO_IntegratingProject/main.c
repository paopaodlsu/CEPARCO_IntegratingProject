#include "matrix.h"

#include <windows.h>

#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define multiplicationRepetitions 10
#define maxRepetitionsPerTimingBatch 10000000
#define minimumTimingSeconds 0.01
#define correctnessTolerance 1.0e-4f
#define inputBufferSize 128

typedef void (*MatrixMultiplyFunction)(
    const Matrix *a,
    const Matrix *b,
    Matrix *c
);

enum {
    sessionError = -1,
    sessionEof = 0,
    sessionComplete = 1
};

static int readInputLine(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;
    int ch;

    fputs(prompt, stdout);
    fflush(stdout);

    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return 1;
    }

    if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return -1;
    }

    return 1;
}

static int readDimension(const char *prompt, size_t *value)
{
    char input[inputBufferSize];
    char *start;
    char *end;
    unsigned long long parsedValue;
    int inputStatus;

    for (;;) {
        inputStatus = readInputLine(prompt, input, sizeof(input));
        if (inputStatus == 0) {
            return 0;
        }
        if (inputStatus < 0) {
            puts("Input is too long. Enter one positive whole number.");
            continue;
        }

        start = input;
        while (isspace((unsigned char)*start)) {
            ++start;
        }

        if (*start == '-') {
            puts("Invalid dimension. Enter a positive whole number.");
            continue;
        }

        errno = 0;
        parsedValue = strtoull(start, &end, 10);
        if (start == end || errno == ERANGE) {
            puts("Invalid dimension. Enter a positive whole number.");
            continue;
        }

        while (isspace((unsigned char)*end)) {
            ++end;
        }

        if (*end != '\0' || parsedValue == 0 ||
            parsedValue > (unsigned long long)SIZE_MAX) {
            puts("Invalid dimension. Enter a positive whole number.");
            continue;
        }

        *value = (size_t)parsedValue;
        return 1;
    }
}

static int readCompatibleBRows(size_t aCols, size_t *bRows)
{
    for (;;) {
        if (!readDimension("ENTER MATRIX B ROWS: ", bRows)) {
            return 0;
        }

        if (*bRows == aCols) {
            return 1;
        }

        printf("Matrix B rows must equal Matrix A columns (%zu). "
               "Please re-enter Matrix B rows.\n", aCols);
    }
}

static int askRestart(int *restart)
{
    char input[inputBufferSize];
    char *choice;
    size_t choiceLength;
    int inputStatus;

    for (;;) {
        puts("\nWOULD YOU LIKE TO ENTER DIMENSIONS AGAIN?");
        puts("[Y] Restart");
        puts("[N] Go back");
        inputStatus = readInputLine("ENTER CHOICE: ", input, sizeof(input));
        if (inputStatus == 0) {
            return 0;
        }
        if (inputStatus < 0) {
            puts("Input is too long. Enter Y to Restart or N to Go back.");
            continue;
        }

        choice = input;
        while (isspace((unsigned char)*choice)) {
            ++choice;
        }
        choiceLength = strlen(choice);
        while (choiceLength > 0 &&
               isspace((unsigned char)choice[choiceLength - 1])) {
            choice[--choiceLength] = '\0';
        }

        if ((*choice == 'Y' || *choice == 'y') && choice[1] == '\0') {
            *restart = 1;
            return 1;
        }
        if ((*choice == 'N' || *choice == 'n') && choice[1] == '\0') {
            *restart = 0;
            return 1;
        }

        puts("Invalid choice. Enter Y to Restart or N to Go back.");
    }
}
static double averageMultiplicationTime(
    MatrixMultiplyFunction multiply,
    const Matrix *a,
    const Matrix *b,
    Matrix *c,
    const LARGE_INTEGER *frequency,
    size_t repetitions
)
{
    LARGE_INTEGER start;
    LARGE_INTEGER end;
    size_t repetition;

    if (frequency == NULL || frequency->QuadPart <= 0 || repetitions == 0 ||
        !QueryPerformanceCounter(&start)) {
        return -1.0;
    }

    for (repetition = 0; repetition < repetitions; ++repetition) {
        multiply(a, b, c);
    }

    if (!QueryPerformanceCounter(&end)) {
        return -1.0;
        }

    return ((double)(end.QuadPart - start.QuadPart) /
            (double)frequency->QuadPart) / (double)repetitions;
}

static int readMenuChoice(const char *prompt, int maxChoice, int *choice)
{
    char input[inputBufferSize];
    char *start;
    char *end;
    long parsedValue;
    int inputStatus;

    for (;;) {
        inputStatus = readInputLine(prompt, input, sizeof(input));
        if (inputStatus == 0) {
            return 0;
        }
        if (inputStatus < 0) {
            puts("Input is too long. Enter one of the listed choices.");
            continue;
        }

        start = input;
        while (isspace((unsigned char)*start)) {
            ++start;
        }

        errno = 0;
        parsedValue = strtol(start, &end, 10);
        while (isspace((unsigned char)*end)) {
            ++end;
        }

        if (start == end || *end != '\0' || errno == ERANGE ||
            parsedValue < 1 || parsedValue > maxChoice) {
            printf("Invalid choice. Enter a number from 1 to %d.\n", maxChoice);
            continue;
        }

        *choice = (int)parsedValue;
        return 1;
    }
}
static void printSpeedup(const char *baselineName,
                          double baselineSeconds,
                          double avx2Seconds)
{
    if (baselineSeconds > 0.0 && avx2Seconds > 0.0) {
        printf("AVX2 Speedup vs. %s: %.2fx\n",
               baselineName, baselineSeconds / avx2Seconds);
    } else {
        printf("AVX2 Speedup vs. %s: unavailable (timer resolution)\n",
               baselineName);
    }
}

static int runMatrixSession(int implementation, size_t repetitions)
{
    Matrix a = {0};
    Matrix b = {0};
    Matrix cIjk = {0};
    Matrix cIkj = {0};
    Matrix cAvx2 = {0};
    Matrix *resultMatrix = NULL;
    const char *resultName = NULL;
    size_t aRows;
    size_t aCols;
    size_t bRows;
    size_t bCols;
    double ijkSeconds = -1.0;
    double ikjSeconds = -1.0;
    double avx2Seconds = -1.0;
    LARGE_INTEGER timerFrequency;
    int resultsMatch;
    int sessionStatus = sessionError;

    if (!QueryPerformanceFrequency(&timerFrequency) ||
        timerFrequency.QuadPart <= 0) {
        fprintf(stderr, "Unable to initialize the performance counter.\n");
        goto cleanup;
    }

    if (!readDimension("\nENTER MATRIX A ROWS: ", &aRows) ||
        !readDimension("ENTER MATRIX A COLUMNS: ", &aCols) ||
        !readCompatibleBRows(aCols, &bRows) ||
        !readDimension("ENTER MATRIX B COLUMNS: ", &bCols)) {
        sessionStatus = sessionEof;
        goto cleanup;
    }

    if (!matrixCreate(&a, aRows, aCols) ||
        !matrixCreate(&b, bRows, bCols) ||
        !matrixCreate(&cIjk, aRows, bCols) ||
        !matrixCreate(&cIkj, aRows, bCols) ||
        !matrixCreate(&cAvx2, aRows, bCols)) {
        fprintf(stderr, "Unable to allocate the requested matrices.\n");
        goto cleanup;
    }

    matrixFillRandom(&a);
    matrixFillRandom(&b);

    printf("\nINPUT MATRICES\n\n");
    matrixPrint("Matrix A", &a);
    matrixPrint("Matrix B", &b);

    if (implementation == 1 || implementation == 4) {
        ijkSeconds = averageMultiplicationTime(
            matrixMultiplyIjk, &a, &b, &cIjk, &timerFrequency, repetitions);
    }
    if (implementation == 2 || implementation == 4) {
        ikjSeconds = averageMultiplicationTime(
            matrixMultiplyIkj, &a, &b, &cIkj, &timerFrequency, repetitions);
    }
    if (implementation == 3 || implementation == 4) {
        avx2Seconds = averageMultiplicationTime(
            matrixMultiplyAvx2, &a, &b, &cAvx2, &timerFrequency, repetitions);
    }

    if (((implementation == 1 || implementation == 4) && ijkSeconds < 0.0) ||
        ((implementation == 2 || implementation == 4) && ikjSeconds < 0.0) ||
        ((implementation == 3 || implementation == 4) && avx2Seconds < 0.0)) {
        fprintf(stderr, "The high-resolution performance counter failed.\n");
        goto cleanup;
    }

    if (implementation == 1) {
        resultMatrix = &cIjk;
        resultName = "Sequential i-j-k";
    } else if (implementation == 2) {
        resultMatrix = &cIkj;
        resultName = "Sequential i-k-j";
    } else if (implementation == 3) {
        resultMatrix = &cAvx2;
        resultName = "AVX2 Assembly";
    } else {
        resultMatrix = &cIjk;
        resultName = "Matrix C";
    }

    printf("\nRESULTING MATRIX C (A x B)\n\n");
    matrixPrint(resultName, resultMatrix);

    printf("\nPERFORMANCE COMPARISON (%zu run%s)\n\n",
           repetitions, repetitions == 1 ? "" : "s");
    if (implementation == 1 || implementation == 4) {
        printf("Sequential i-j-k Execution Time: %.6f ms\n",
               ijkSeconds * 1000.0);
    }
    if (implementation == 2 || implementation == 4) {
        printf("Sequential i-k-j Execution Time: %.6f ms\n",
               ikjSeconds * 1000.0);
    }
    if (implementation == 3 || implementation == 4) {
        printf("AVX2 Assembly Execution Time:    %.6f ms\n",
               avx2Seconds * 1000.0);
    }

    if (implementation == 4) {
        printSpeedup("Sequential i-j-k", ijkSeconds, avx2Seconds);
        printSpeedup("Sequential i-k-j", ikjSeconds, avx2Seconds);

        resultsMatch =
            matrixEqualTolerance(&cIjk, &cIkj, correctnessTolerance) &&
            matrixEqualTolerance(&cIjk, &cAvx2, correctnessTolerance) &&
            matrixEqualTolerance(&cIkj, &cAvx2, correctnessTolerance);

        printf("\nCORRECTNESS VERIFICATION\n\n");
        printf("Sequential i-j-k vs. Sequential i-k-j: %s\n",
               matrixEqualTolerance(&cIjk, &cIkj,
                   correctnessTolerance) ? "PASSED" : "FAILED");
        printf("Sequential i-j-k vs. AVX2 Assembly:    %s\n",
               matrixEqualTolerance(&cIjk, &cAvx2,
                   correctnessTolerance) ? "PASSED" : "FAILED");
        printf("Sequential i-k-j vs. AVX2 Assembly:    %s\n",
               matrixEqualTolerance(&cIkj, &cAvx2,
                   correctnessTolerance) ? "PASSED" : "FAILED");

        if (!resultsMatch) {
            fprintf(stderr, "\nOne or more matrix results do not match.\n");
            goto cleanup;
        }
        printf("\nAll results match within the tolerance %.1e.\n",
               (double)correctnessTolerance);
    }

    sessionStatus = sessionComplete;

cleanup:
    matrixDestroy(&cAvx2);
    matrixDestroy(&cIkj);
    matrixDestroy(&cIjk);
    matrixDestroy(&b);
    matrixDestroy(&a);
    return sessionStatus;
}
int main(void)
{
    int implementation;
    int runOption;
    int restart;
    int sessionStatus;
    int exitCode = 0;
    size_t repetitions;

    srand((unsigned int)time(NULL));

    for (;;) {
        printf("\nGROUP 5's AVX2 MATRIX MULTIPLICATION PERFORMANCE\n\n");
        puts("SELECT IMPLEMENTATION");
        puts("[1] I-J-K Sequential C Implementation");
        puts("[2] I-K-J Sequential C Implementation");
        puts("[3] AVX2 Implementation");
        puts("[4] ALL");
        puts("[5] Exit");
        if (!readMenuChoice("ENTER CHOICE: ", 5, &implementation)) {
            break;
        }
        if (implementation == 5) {
            break;
        }

        puts("\nSELECT RUN COUNT");
        puts("[1] Run once");
        puts("[2] Average 30 runs");
        if (!readMenuChoice("ENTER CHOICE: ", 2, &runOption)) {
            break;
        }
        repetitions = runOption == 1 ? 1 : 30;

        restart = 1;
        do {
            sessionStatus = runMatrixSession(implementation, repetitions);
            if (sessionStatus == sessionEof) {
                return exitCode;
            }
            if (sessionStatus == sessionError) {
                exitCode = 1;
                break;
            }
            exitCode = 0;

            if (!askRestart(&restart)) {
                return exitCode;
            }
        } while (restart);

        if (!restart) {
            (void)system("cls");
        }
    }

    return exitCode;
}