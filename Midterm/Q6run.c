#include <stdio.h>

#define M 1.0
#define dt 0.0001
#define T 5.0

int main() {
    FILE *file = fopen("output2.dat", "w");
    if (!file) {
        printf("Error opening file!\n");
        return 1;
    }

    // 初始位置與速度
    double x[4] = {0.0, 1.0, 0.0, 0.0};
    double v[4] = {0.0, 0.0, 0.0, 0.0};
    double a[4] = {0.0, 0.0, 0.0, 0.0};
    double k[5] = {0.5, 1.0, 1.5, 2.0, 2.5}; // k1~k5

    int steps = (int)(T / dt);

    for (int step = 0; step < steps; step++) {
        // 計算加速度
        a[0] = -((k[0] + k[1]) * x[0] - k[1] * x[1]) / M;
        a[1] = -(-k[1] * x[0] + (k[1] + k[2]) * x[1] - k[2] * x[2]) / M;
        a[2] = -(-k[2] * x[1] + (k[2] + k[3]) * x[2] - k[3] * x[3]) / M;
        a[3] = -(-k[3] * x[2] + (k[3] + k[4]) * x[3]) / M;

        // 更新速度與位置
        for (int i = 0; i < 4; i++) {
            v[i] += a[i] * dt;
            x[i] += v[i] * dt;
        }

        // 每隔 1000 步輸出一次
        if (step % 1000 == 0) {
            fprintf(file, "%.4f\t%.6f\t%.6f\t%.6f\t%.6f\n", step * dt, x[0], x[1], x[2], x[3]);
        }
    }

    fclose(file);
    printf("Simulation complete. Data saved to output2.dat\n");
    return 0;
}
