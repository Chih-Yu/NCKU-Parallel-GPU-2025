import numpy as np
import matplotlib.pyplot as plt

# 讀取資料
data = np.loadtxt('results.txt')

x = data[:,0]
y = data[:,1]
body = data[:,2]
T = data[:,3]

# 假設是 1070x1070 網格
NX, NY = 1070, 1070

# reshape 成 2D 格式
cx = x.reshape((NY, NX))
cy = y.reshape((NY, NX))
body_grid = body.reshape((NY, NX))
T_grid = T.reshape((NY, NX))

# 畫圖
# plt.figure(figsize=(8, 4))

# 畫溫度填色圖（凸顯溫度）
cf = plt.contourf(cx, cy, T_grid, cmap='jet')  # 你可以改用 'jet', 'plasma' 等 colormap

# 畫孔洞輪廓
plt.contour(cx, cy, body_grid, levels=[0.5], colors='k')

plt.gca().set_aspect('equal', adjustable='box')
plt.xlabel('Location x (m)')
plt.ylabel('Location y (m)')
plt.title('Temperature Distribution')
plt.colorbar(cf, label='Temperature (°C or K)')  # 根據單位自行修改

plt.tight_layout()
plt.show()
