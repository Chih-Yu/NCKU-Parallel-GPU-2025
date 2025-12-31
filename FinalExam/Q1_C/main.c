#include <stdio.h>

#define N 10000

float cx[N];
float T[N];

void Load_Input_Data() {
    printf("Load the data from input.txt\n");

    FILE *fp = fopen("input.txt", "r");
    /*
        input.txt has data in this format:
        %g\t%g\n
        i.e. tab delimited with two columns  
        0.99925 2.49261e-29
        0.99935 2.48049e-29
        0.99945 2.47005e-29
        0.99955 2.46129e-29
        0.99965 2.45425e-29
        0.99975 2.44893e-29
        0.99985 2.44537e-29
        0.99995 2.44357e-29
        The first column is cx, 2nd column is T
        There are 10,000 lines of data.
        Please don't use the rewind() function.
        */
    for (int i = 0; i < N; ++i) {
        // if (fscanf(fp, "%f\t%f", &cx[i], &T[i]) != 2) {
        //     fprintf(stderr, "Error: Invalid format in input.txt at line %d\n", i + 1);
        //     fclose(fp);
        //     exit(1);
        // }
        fscanf(fp, "%f\t%f", &cx[i], &T[i]);
    }
    fclose(fp);

}

void Find_Maximum_Temperature() {
    float max_temperature = -1000.0;
    float max_location = -1.0;
    printf("Finding the maximum temperature and location\n");
    printf("from the file input.txt\n");

    // Use the CPU to pass this question. OR
    // Use the GPU - using parallel reduction - to get bonus marks.

    for (int i = 0; i < N; ++i) {
        if (T[i] > max_temperature) {
            max_temperature = T[i];
            max_location = cx[i];
        }
    }


    // Print the result. Do not change this string!
    printf("Max. temperature = %g at location = %g\n", max_temperature, max_location);
}

int main() {
    Load_Input_Data();
    Find_Maximum_Temperature();
}
