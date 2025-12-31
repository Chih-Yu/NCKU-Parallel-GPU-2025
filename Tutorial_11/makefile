all: GPU CPU
	nvcc main.o tutorial_11.o -code=sm_80 -arch=compute_80 -o main.exe
GPU:
	nvcc tutorial_11.cu -c -code=sm_80 -arch=compute_80 
CPU:
	g++ main.c -c
clean:
	rm *.o main.exe