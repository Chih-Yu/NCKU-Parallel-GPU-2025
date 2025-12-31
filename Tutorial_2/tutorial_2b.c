#include <stdio.h>

#define k 10.0      // 彈簧常數 
#define M 1.0      // 質量
#define dt 0.0001    // 時間步長
#define T 5.0     // 總模擬時間

void Compute_Accelerations(double x1, double x2, double x3, double *a1, double *a2, double *a3) {
    *a1 = (-k * x1 + 2 * k * (x2 - x1)) / M;
    *a2 = (-2 * k * (x2 - x1) + 3 * k * (x3 - x2)) / M;
    *a3 = (-3 * k * (x3 - x2)) / M;
}

int main() {
    FILE *file = fopen("output2.dat", "w");
    if (!file) {
        printf("Error opening file!\n");
        return 1;
    }

    // 初始條件
    double x1 = 0.0, x2 = 0.0, x3 = 0.1;  // 初始位置
    double v1 = 0.0, v2 = 0.0, v3 = 0.0;  // 初始速度
    double a1, a2, a3, t = 0.0;

    fprintf(file, "# Time\t x1\t v1\t a1\t x2\t v2\t a2\t x3\t v3\t a3\n");

    while (t <= T) {
        // 計算加速度
        Compute_Accelerations(x1, x2, x3, &a1, &a2, &a3);

        // 輸出數據
        fprintf(file, "%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\n",
                t, x1, v1, a1, x2, v2, a2, x3, v3, a3);

        // Euler method
        v1 += a1 * dt;
        v2 += a2 * dt;
        v3 += a3 * dt;
        x1 += v1 * dt;
        x2 += v2 * dt;
        x3 += v3 * dt;

        t += dt;
    }

    fclose(file);
    printf("Simulation complete. Data saved to output.dat\n");
    return 0;
}
