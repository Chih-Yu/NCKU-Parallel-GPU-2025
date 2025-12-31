#include <stdio.h>
#include <stdlib.h>

#define FMT "%-20.10e"

// 系統參數
double alpha, beta, delta, gamma, h;

typedef struct {
    double prey;
    double predator;
} State;

double dprey(double prey, double predator) {
    return (prey * alpha - prey * predator * beta);
}

double dpredator(double prey, double predator) {
    return (predator * delta * prey - gamma * predator);
}

State rk4(double prey, double predator) {
    // K1
    double kx1 = h * dprey(prey, predator);
    double ky1 = h * dpredator(prey, predator);
    // K2
    double kx2 = h * dprey(prey + 0.5 * kx1, predator + 0.5 * ky1);
    double ky2 = h * dpredator(prey + 0.5 * kx1, predator + 0.5 * ky1);
    // K3
    double kx3 = h * dprey(prey + 0.5 * kx2, predator + 0.5 * ky2);
    double ky3 = h * dpredator(prey + 0.5 * kx2, predator + 0.5 * ky2);
    // K4
    double kx4 = h * dprey(prey + kx3, predator + ky3);
    double ky4 = h * dpredator(prey + kx3, predator + ky3);

    State newState;
    newState.prey = prey + (kx1 + 2 * (kx2 + kx3) + kx4) / 6;
    newState.predator = predator + (ky1 + 2 * (ky2 + ky3) + ky4) / 6;
    return newState;
}

int main() {
    // 初始條件
    double prey = 10, predator = 10, time = 0.0, endtime = 100.0;
    h = 1e-3;
    alpha = 1.1;
    beta = 0.4;
    gamma = 0.4;
    delta = 0.1;

    FILE *output = fopen("output1.dat", "w");
    if (!output) {
        perror("無法開啟輸出文件");
        return EXIT_FAILURE;
    }

    fprintf(output, "#%-19s%-20s%-20s\n", "Time", "Prey", "Predator");

    while (time <= endtime) {
        State newState = rk4(prey, predator);
        prey = newState.prey;
        predator = newState.predator;
        fprintf(output, FMT FMT FMT "\n", time, prey, predator);
        time += h;
    }

    fclose(output);
    return EXIT_SUCCESS;
}
