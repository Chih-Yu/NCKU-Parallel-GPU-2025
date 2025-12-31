all: GPU CPU
	nvcc -O3 main.o tutorial_8.o -arch=compute_80 -o tutorial_8.exe
GPU:
	nvcc -O3 tutorial_8.cu -c -arch=compute_80 -code=sm_80
CPU:
	g++ -O3 tutorial_8.c -c -o main.o
clean:
	rm *.o tutorial_8.exe