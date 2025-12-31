# Tutorial 11: Finite Element Method with Conjugate Gradient Solver

## Main Calculation

This tutorial performs displacement analysis using the Conjugate Gradient (CG) method.

###  Build Instructions

1. Clean previous builds:
```bash
make clean
```

2. Compile the program:
```bash
make
```
3. Run the executable:
bash
```
./main.exe
```
### Output Files
- result_x.txt
Contains the final displacement vector of the structure.

- result_R.txt
Records the $R^{T}R$ value (residual norm) at each iteration, showing the convergence behavior of the CG method.

## Bonus: Visualization
Located in the Bonus/ folder.
Run the script
```Matlab
Disk_Brake.m
```
### Output Image
- displacement.jpg
Shows the mesh with nodal displacements visually represented.

- stress.jpg
Displays the stress distribution within the disk brake.
