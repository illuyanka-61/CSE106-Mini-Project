
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>

#define NUM_TESTS 5
#define REPEATS 5

// Generate a random directed graph
void generateGraph(unsigned char *matrix, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
            {
                matrix[(size_t)i * n + j] = 0;
            }
            else
            {
                matrix[(size_t)i * n + j] = rand() % 2;
            }
        }
    }
}

// Calculate in-degrees and out-degrees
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

// Verify the directed graph degree property
int verifyDegrees(
    const unsigned int *inDegree,
    const unsigned int *outDegree,
    int n,
    unsigned long long *totalIn,
    unsigned long long *totalOut)
{
    *totalIn = 0;
    *totalOut = 0;

    for (int i = 0; i < n; i++)
    {
        *totalIn += inDegree[i];
        *totalOut += outDegree[i];
    }

    return *totalIn == *totalOut;
}

int main()
{
    const int sizes[NUM_TESTS] = {
        1000, 2000, 3000, 4000, 5000
    };

    srand((unsigned int)time(NULL));

    // Create CSV results file
    FILE *csvFile = fopen("results.csv", "w");

    if (csvFile == NULL)
    {
        printf("Error: Could not create results.csv\n");
        return 1;
    }

    fprintf(csvFile,
        "Vertices,Total_In_Degree,Total_Out_Degree,"
        "Average_Time_ms,Verification\n");

    printf("========================================\n");
    printf(" CSE106 - DISCRETE MATHEMATICS\n");
    printf(" MINI PROJECT 1: DIRECTED GRAPH\n");
    printf("========================================\n");

    printf("\nExecution Time Results:\n");

    for (int test = 0; test < NUM_TESTS; test++)
    {
        int n = sizes[test];

        size_t matrixSize = (size_t)n * n;

        unsigned char *matrix =
            malloc(matrixSize * sizeof(unsigned char));

        unsigned int *inDegree =
            malloc((size_t)n * sizeof(unsigned int));

        unsigned int *outDegree =
            malloc((size_t)n * sizeof(unsigned int));

        if (matrix == NULL ||
            inDegree == NULL ||
            outDegree == NULL)
        {
            printf("Memory allocation failed for n = %d\n", n);

            free(matrix);
            free(inDegree);
            free(outDegree);
            fclose(csvFile);

            return 1;
        }

        // Step 1: Generate the graph (not timed)
        generateGraph(matrix, n);

        double totalTime = 0.0;

        // Step 2: Calculate degrees and measure time
        for (int repeat = 0; repeat < REPEATS; repeat++)
        {
            // Reset arrays outside the timed section
            memset(inDegree, 0,
                   (size_t)n * sizeof(unsigned int));

            memset(outDegree, 0,
                   (size_t)n * sizeof(unsigned int));

            clock_t start = clock();

            if (start == (clock_t)-1)
            {
                printf("Clock measurement failed.\n");

                free(matrix);
                free(inDegree);
                free(outDegree);
                fclose(csvFile);

                return 1;
            }

            calculateDegrees(
                matrix, inDegree, outDegree, n);

            clock_t end = clock();

            if (end == (clock_t)-1)
            {
                printf("Clock measurement failed.\n");

                free(matrix);
                free(inDegree);
                free(outDegree);
                fclose(csvFile);

                return 1;
            }

            double elapsedTime =
                ((double)(end - start) * 1000.0)
                / CLOCKS_PER_SEC;

            totalTime += elapsedTime;
        }

        double averageTime = totalTime / REPEATS;

        // Step 3: Verify results (not timed)
        unsigned long long totalIn, totalOut;

        int verified = verifyDegrees(
            inDegree, outDegree, n,
            &totalIn, &totalOut);

        // Display results
        printf("\nNumber of Vertices: %d\n", n);

        printf("Total In-Degree  : %llu\n", totalIn);
        printf("Total Out-Degree : %llu\n", totalOut);

        printf("Verification: %s\n",
               verified ? "SUCCESS" : "FAILED");

        printf("Average Execution Time: %.4f ms\n",
               averageTime);

        // Write results to CSV
        fprintf(csvFile,
            "%d,%llu,%llu,%.4f,%s\n",
            n, totalIn, totalOut,
            averageTime,
            verified ? "SUCCESS" : "FAILED");

        printf("----------------------------------------\n");

        // Release memory
        free(matrix);
        free(inDegree);
        free(outDegree);

        if (!verified)
        {
            printf("Degree verification failed!\n");

            fclose(csvFile);
            return 1;
        }
    }

    fclose(csvFile);

    printf("\nAll test cases completed successfully.\n");
    printf("Results saved to results.csv\n");

    return 0;
}
