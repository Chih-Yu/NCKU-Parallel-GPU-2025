import numpy as np
import matplotlib.pyplot as plt

# 讀取檔案中的數據，並轉換成 numpy 矩陣
filename = "/Users/suchihyu/Desktop/CPUGPU/FinalExam/Q3_Cuda/results.txt"
with open(filename, "r") as file:
    data = []
    for line in file:
        row = list(map(float, line.split()))  # 以空白分隔數據並轉為浮點數
        data.append(row)

# 將數據轉為 numpy 矩陣
matrix = np.array(data)

# 設置等高線的層級（增加間隔數，讓等高線更密集）
levels = np.linspace(np.min(matrix), np.max(matrix), 20)  # 產生 50 個等高線層級

# 繪製等高線圖
plt.figure(figsize=(8, 6))
contour = plt.contourf(matrix, levels=levels, cmap="viridis")  # 設定 levels
plt.colorbar(contour)  # 顯示色階
plt.title("Contour Plot from result.txt with More Levels")
plt.xlabel("X-axis")
plt.ylabel("Y-axis")
plt.savefig("plot_CG.jpg")
plt.show()
