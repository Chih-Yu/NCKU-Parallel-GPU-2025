# Question 3

This code solves another convection problem - flow of a cold gas over a 2D hot plate.

This code **currently works**, and produces this result (Temperature Contours):

![image](./Q3_Result.png)

The main function which does the computing is the Solve() function. In the solve function, a small function is used to compute the flow speed:

```c
float Compute_Velocity(float x, float y) {
    // Estimate the velocity based on the boundary layer thickness
    float BL = 5.0*x/sqrtf(Re);
    if (y > BL) {
        return U;
    } else {
        return U*sin(0.5*3.14159*y/BL);
    }
}

```


## Your mission (50 marks)

Rewrite this code (without using any AI) to use CUDA and run the computation on the GPU. This should include:

* Writing code to select a GPU to use (**5 marks**)

* Update the Allocate_Memory() and Free_Memory() functions to allocate two new variables - d_Temp and d_Temp_new - on the GPU. (**5 marks**)

* Copy the initial temperature (Temp) from the host to the device (d_Temp). (**5 marks**)

* Write a \_\_device\_\_ function called Compute_Velocity_GPU(float x, float y) to compute the velocity at x,y on the GPU. (**10 marks**)

* Write a \_\_global\_\_ function called Compute_Temperature_GPU(float *d_Temp, float *d_Temp_new) to compute the new temperature, (**20 marks**)

* Copy the new temperature (d_Temp_new) over the old temperature (d_Temp) (**5 marks**) and

* Copy the temperature back to the CPU when complete (**5 marks**)

Your code should still save the results to file (results.txt) - this file will be loaded and checked for correctness. **Do not change the format of the results.txt file**.

You **DO NOT** need to make any graphs.

## Notes

This CPU code takes approximately 12 minutes to run on one CPU.

Your score (50 marks) will be modified if:

* It does not make and run, or I cannot load results.txt (-50%)
* It runs, but does not produce the correct result (-25%)
* It runs, but the code is VERY BADLY written (-10%),
* It runs correctly (0%), and
* It runs correctly and faster than expected (+25%).

Ways you might get it to run faster than expected:  
* Using shared memory,
* Using an optimal number of threads per blocks.
* Meow Meow Meow Meow Meow.

Ways to write slow code, or lose marks because your code is badly written:
* Copy what the AI said to do in your tutorial assignments.

