import matplotlib.pyplot as plt
import numpy as np

# 讀取 result_R.txt 的數據
data = np.loadtxt("result_R.txt")

# 產生 x 軸為迭代次數
iterations = np.arange(1, len(data) + 1)

# 畫圖
plt.figure(figsize=(8, 5))
plt.plot(iterations, data, marker='o', linestyle='-')
plt.xlabel("Iteration")
plt.ylabel("Value from result_R (e.g., alpha or ||R||²)")
plt.title("Convergence Behavior")
# plt.yscale("log")  # 如果數值變化大，建議用對數座標
plt.grid(True)
plt.tight_layout()
plt.show()
