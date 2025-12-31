all: GPU CPU
	nvcc -O3 main.o tutorial_10.o -arch=compute_80 -o tutorial_10.exe
GPU:
	nvcc -O3 tutorial_10.cu -c -arch=compute_80 -code=sm_80
CPU:
	g++ -O3 tutorial_10.c -c -o main.o
clean:
	rm *.o tutorial_10.exe
plot:
	python3 plot.py