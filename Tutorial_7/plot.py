import numpy as np
import matplotlib.pyplot as plt

# Load data
data = np.loadtxt("results.txt")

x = data[:, 0]
y = data[:, 1]
body = data[:, 2]

# Grid dimensions
NX = 100
NY = 100

# Reshape to 2D grid
X = x.reshape((NY, NX))
Y = y.reshape((NY, NX))
Body = body.reshape((NY, NX))

# Plot
plt.figure(figsize=(8, 4))  # 長方形寬高比（可微調）
plt.contourf(X, Y, Body, levels=[0.5, 1.5], colors='black')
plt.title("Body Shape")
plt.xlabel("x")
plt.ylabel("y")

# 手動設定顯示區域來維持長方形
plt.axis([0, 1.0, 0, 0.5])  # x: 0~1, y: 0~0.5
plt.tight_layout()
plt.show()
