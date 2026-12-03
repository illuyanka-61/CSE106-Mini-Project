#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_TESTS 5
#define REPEATS 5

void generate_graph();
void calculate_degrees();
int verify_degrees();

int main() {
    const int sizes[NUM_TESTS] = {1000, 2000, 3000, 4000, 5000};

    srand((unsigned int)time(NULL));

    FILE *csvFile = fopen("results.csv", "w");

    if (csvFile == NULL) {
        printf("Error: could not create results.csv\n");
        return 1;
    }

    fprintf(csvFile, "Vertices,Total in-degrees,Total out-degrees," "Average Time MS,Verification\n");

    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf(" CSE106 - DISCRETE MATHEMATICS\n");
    printf(" MINI PROJECT 1: DIRECTED GRAPH\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    printf("\nExecution Time Results:\n");

    for (int i = 0; i < NUM_TESTS; i++) {
        int n = sizes[i];

        size_t matrix_size = (size_t)n * n;

        unsigned char *matrix = malloc(matrix_size * sizeof(unsigned char));
        unsigned int *in_degree = malloc((size_t)n * sizeof(unsigned int));
        unsigned int *out_degree = malloc((size_t)n * sizeof(unsigned int));
    
        if (matrix == NULL || in_degree == NULL || out_degree == NULL) {
            printf("Memory allocation failed for n = %d\n", n);

            free(matrix);
            free(in_degree);
            free(out_degree);
            fclose(csvFile);

            return 1;
        }

        generate_graph(matrix, n);
        double total_time = 0.0;

        for (int r = 0; r < REPEATS; r++) {
            memset(in_degree, 0, (size_t)n * sizeof(unsigned int));
             memset(out_degree, 0, (size_t)n * sizeof(unsigned int));

            clock_t start = clock();

            if (start == (clock_t)-1) {
                printf("Clock measurement failed.\n");

                free(matrix);
                free(in_degree);
                free(out_degree);
                fclose(csvFile);

                return 1;
            }

            calculate_degrees(matrix, in_degree, out_degree, n);
            clock_t end = clock();

            if (end == (clock_t)-1)
            {
                printf("Clock measurement failed.\n");

                free(matrix);
                free(in_degree);
                free(out_degree);
                fclose(csvFile);

                return 1;
            }

            double elapsed_time = ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;
            total_time += elapsed_time;
        }

        double average_time = total_time / REPEATS;

        unsigned long long total_in, total_out;

        int verified = verify_degrees (in_degree, out_degree, n, &total_in, &total_out);

        printf("\nNumber of Vertices: %d\n", n);
        printf("Total In-Degree  : %llu\n", total_in);
        printf("Total Out-Degree : %llu\n", total_out);
        printf("Verification: %s\n", verified? "SUCCESS" : "FAILED");
        printf("Average Execution Time: %.4f ms\n", average_time);

        fprintf(csvFile, "%d,%llu,%llu,%.4f,%s\n", n, total_in, total_out, average_time, verified? "SUCCESS" : "FAILED");
        printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

        free(matrix);
        free(in_degree);
        free(out_degree);

        if (!verified) {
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

void generate_graph(unsigned char *matrix, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                matrix[(size_t)i * n + j] = 0;
            }
            else {
                matrix[(size_t)i * n + j] = rand() % 2;
            }
        }
    }
}

void calculate_degrees(const unsigned char *matrix, unsigned int *in_degree, unsigned int *out_degree, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[(size_t)i * n + j] == 1) {
                out_degree[i]++;
                in_degree[j]++;
            }
        }
    }
}

int verify_degrees(const unsigned int *in_degree, const unsigned int *out_degree, int n, unsigned long long *total_in, unsigned long long *total_out) {
    *total_in = 0;
    *total_out = 0;

    for (int i = 0; i < n; i++) {
        *total_in += in_degree[i];
        *total_out += out_degree[i];
    }

    return *total_in == *total_out;
}