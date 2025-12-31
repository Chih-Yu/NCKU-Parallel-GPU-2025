all: GPU CPU
	nvcc main.o tutorial_7.o -arch=compute_80 -o tutorial_7.exe
GPU:
	nvcc tutorial_7.cu -c -arch=compute_80 
CPU:
	g++ tutorial_7.c -c -o main.o
clean:
	rm *.o tutorial_7.exe