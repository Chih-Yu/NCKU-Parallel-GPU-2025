all: GPU CPU
	nvcc -O3 main.o tutorial_9.o -arch=compute_80 -o tutorial_9.exe
GPU:
	nvcc -O3 tutorial_9.cu -c -arch=compute_80 -code=sm_80
CPU:
	g++ -O3 tutorial_9.c -c -o main.o
clean:
	rm *.o tutorial_9.exe
plot:
	python3 plot.py