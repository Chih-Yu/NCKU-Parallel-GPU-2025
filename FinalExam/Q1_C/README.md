# Question 1

Your mission here is quite simple: the main.c file contains incomplete code.

Your code should:

* Allocate memory for N = 10000 floats for two variables: x, and T.
* Load the two arrays found in the input.txt file. This file contains 10000 lines of data in this format (this is a small piece):

```
...
0.99555 4.08842e-29
0.99565 4.01428e-29
0.99575 3.94207e-29
0.99585 3.87174e-29
0.99595 3.80328e-29
0.99605 3.73667e-29
0.99615 3.67189e-29
0.99625 3.6089e-29
0.99635 3.5477e-29
0.99645 3.48825e-29
0.99655 3.43055e-29
0.99665 3.37458e-29
0.99675 3.32032e-29
0.99685 3.26775e-29
0.99695 3.21686e-29
0.99705 3.16764e-29
0.99715 3.12007e-29
...
```

* Iterate over these values, and identify:
    * The largest temperature in the data set, and
    * The location of the largest temperature in the data set

Your code should then print out the maximum temperature and its location.

## Notes

Your marks will be assigned using this guide:
* Your code correctly loads the data set (without using the rewind function) (**10 marks**),
* Your code correctly computes the maximum temperature and location (**10 marks**).

Your marks will be adjusted:
* If I cannot make your code, or execute it (-50%).
* It returns the incorrect maximum temperature or location (-25%).
* You write code which doesn't make sense. (-20%).
* You write this code in CUDA, and use the GPU to compute the maximum
temperature and its location using parallel reduction. (+10%)