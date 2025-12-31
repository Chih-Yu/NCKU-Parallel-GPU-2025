import numpy as np
import matplotlib.pyplot as plt

data = np.loadtxt('results.txt')

NY, NX = 100, 100

x = data[:, 0]
y = data[:, 1]
T = data[:, 3]
body = data[:,2]
body_grid = body.reshape((NY, NX))

cx = x.reshape((NY, NX))
cy = y.reshape((NY, NX))

# 開一張圖並畫出溫度分佈
plt.figure(figsize=(8, 4))  # 建議這一行放在最前面，建立畫布

# 畫溫度填色圖
tri = plt.tricontourf(x, y, T, levels=50, cmap='rainbow')

# 加入body輪廓線在同一張圖上
plt.contour(cx, cy, body_grid, levels=[0.5], colors='k')

# 顯示設定
plt.colorbar(tri, label='Temperature')
plt.xlabel('x')
plt.ylabel('y')
plt.title('Temperature Distribution')
plt.tight_layout()
plt.show()
