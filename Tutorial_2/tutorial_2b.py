import numpy as np
import matplotlib.pyplot as plt

# 讀取數據
data = np.loadtxt("output2.dat", skiprows=1)
time, x1, v1, a1, x2, v2, a2, x3, v3, a3 = data.T

plt.plot(time, x1, label="Mass 1 (x1)")
plt.plot(time, x2, label="Mass 2 (x2)")
plt.plot(time, x3, label="Mass 3 (x3)")
plt.xlabel("Time")
plt.ylabel("Position")
plt.legend()
plt.show()
