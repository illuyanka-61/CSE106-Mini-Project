
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>

#define NUM_TESTS 5
#define REPEATS 5

// Generate a random directed graph using an adjacency matrix
void generateGraph(unsigned char *matrix, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
            {
                matrix[(size_t)i * n + j] = 0; // No self-loops
            }
            else
            {
                matrix[(size_t)i * n + j] = rand() % 2;
            }
        }
    }
}

// Calculate the in-degree and out-degree of every vertex
void calculateDegrees(
    const unsigned char *matrix,
    unsigned int *inDegree,
    unsigned int *outDegree,
    int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (matrix[(size_t)i * n + j] == 1)
            {
                outDegree[i]++;
                inDegree[j]++;
            }
        }
    }
}

// Verify that total in-degree equals total out-degree
int verifyDegrees(
    const unsigned int *inDegree,
    const unsigned int *outDegree,
    int n)
{
    unsigned long long totalIn = 0;
    unsigned long long totalOut = 0;

    for (int i = 0; i < n; i++)
    {
        totalIn += inDegree[i];
        totalOut += outDegree[i];
    }

    printf("Total In-Degree  : %llu\n", totalIn);
    printf("Total Out-Degree : %llu\n", totalOut);

    return totalIn == totalOut;
}

int main()
{
    const int sizes[NUM_TESTS] = {1000, 2000, 3000, 4000, 5000};

    // Initialize the random number generator
    srand((unsigned int)time(NULL));

    printf("========================================\n");
    printf(" CSE106 - DISCRETE MATHEMATICS\n");
    printf(" MINI PROJECT 1: DIRECTED GRAPH\n");
    printf("========================================\n");

    printf("\nExecution Time Results:\n");
    printf("----------------------------------------\n");

    for (int test = 0; test < NUM_TESTS; test++)
    {
        int n = sizes[test];

        // Allocate memory dynamically
        size_t matrixSize = (size_t)n * n;

        unsigned char *matrix = malloc(matrixSize * sizeof(unsigned char));
        unsigned int *inDegree = malloc(n * sizeof(unsigned int));
        unsigned int *outDegree = malloc(n * sizeof(unsigned int));

        if (matrix == NULL || inDegree == NULL || outDegree == NULL)
        {
            printf("Memory allocation failed for n = %d\n", n);

            free(matrix);
            free(inDegree);
            free(outDegree);

            return 1;
        }

        // Step 1: Generate the random directed graph
        generateGraph(matrix, n);

        // Step 2: Measure degree calculation time
        clock_t start = clock();

        for (int repeat = 0; repeat < REPEATS; repeat++)
        {
            memset(inDegree, 0, n * sizeof(unsigned int));
            memset(outDegree, 0, n * sizeof(unsigned int));

            calculateDegrees(matrix, inDegree, outDegree, n);
        }

        clock_t end = clock();

        // Calculate average execution time in milliseconds
        double totalTime =
            ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;

        double averageTime = totalTime / REPEATS;

        // Step 3: Verify degree equality
        printf("\nNumber of Vertices: %d\n", n);

        if (verifyDegrees(inDegree, outDegree, n))
        {
            printf("Verification: SUCCESS\n");
        }
        else
        {
            printf("Verification: FAILED\n");
        }

        printf("Average Execution Time: %.4f ms\n", averageTime);

        printf("----------------------------------------\n");

        // Release allocated memory
        free(matrix);
        free(inDegree);
        free(outDegree);
    }

    printf("\nAll test cases completed.\n");

    return 0;
}
