import numpy as np
import matplotlib.pyplot as plt

# 讀取資料
data = np.loadtxt('results.txt')

x = data[:,0]
y = data[:,1]
body = data[:,2]
T = data[:,3]

# 假設是 100x100 網格
NX, NY = 100, 100

# reshape 成 2D 格式
cx = x.reshape((NY, NX))
cy = y.reshape((NY, NX))
body_grid = body.reshape((NY, NX))
T_grid = T.reshape((NY, NX))

# 畫圖
plt.figure(figsize=(8, 4))

# 畫孔洞輪廓
plt.contour(cx, cy, body_grid, levels=[0.5], colors='k')

# 畫溫度等高線
cs = plt.contour(cx, cy, T_grid)

plt.gca().set_aspect('equal', adjustable='box')
plt.xlabel('Location x (m)')
plt.ylabel('Location y (m)')
plt.title('Temperature')
plt.colorbar(cs)

plt.tight_layout()
print(body_grid)
# plt.show()

