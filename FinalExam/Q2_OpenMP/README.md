# Question 2

This code solves a convection problem - a hot pocket of gas flowing in a tube flows down the tube, with the temperature spreading to the surrounding gas as it flows down the pipe.

This code currently works, and produces this result:

![image](./Q2_Result.png)

The main function which does the computing is the Solve() function. This will be where all of your work should be done.

```c
void Solve() {    
    // Take time steps
    for (int step = 0; step < NO_STEPS; step++) {

        // Compute the new T value in each cell
        for (int i = 0; i < N; i++) {
            float TL, TC, TR, FL, FR;
            TC = Temp[i];
            ...

            (More code, not shown here)

            ...

        // Now update the temperature
        for (int i = 0; i < N; i++) {
            Temp[i] = Temp_new[i];
        }
    }
}
```

When this code runs, it saves the results to a file (results.txt). When solving this problem, **do not change the format** of the results.txt file.

Note: This code takes approximately 15 seconds to run.

## Your mission (30 marks)

Update the Solve() function to use OpenMP, using OpenMP. Your code changes should:

* Select the correct number of OpenMP threads to use (**5 marks**),
* Make correct use of the **#pragma omp parallel** directive. (**10 marks**)
* Make correct use of the **#pragma omp for** directive. (**10 marks**)
* Correctly compute the maximum temperature each step using OpenMP (**5 marks**)

Your code should continue to save the results.txt file, in the same format. This file will be used to check your results.

Your code should continue to print the maximum temperature every 1000 steps. This output will also be used to check your results.

You **DO NOT** need to make any graphs.

### Notes

Your score (30 marks) will be modified if:

* It does not make and run, or I cannot load results.txt (-50%)
* It runs, but does not produce the correct result (-25%)
* It runs, but the code is VERY BADLY written (-10%),
* It runs correctly (0%), and
* It runs correctly and faster than expected (+25%).
