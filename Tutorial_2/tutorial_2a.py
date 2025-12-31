import numpy as np
import matplotlib.pyplot as plt
# import pandas as pd

def plot_data(filename):
    # 讀取數據
    data = np.loadtxt(filename, skiprows=1)  # 跳過標題行
    # data = pd.read_csv(filename, delimiter = '    ', header = 0)
    time = data[:, 0]
    prey = data[:, 1]
    predator = data[:, 2]
    
    # 繪製圖表
    plt.figure(figsize=(10, 5))
    plt.plot(time, prey, label='Prey', color='blue')
    plt.plot(time, predator, label='Predator', color='red')
    plt.xlabel('Time')
    plt.ylabel('Population')
    plt.title('Prey-Predator Population Over Time')
    plt.legend()
    plt.grid()
    
    # 顯示圖表
    plt.show()

# 使用 .dat 檔案作為輸入
plot_data("output1.dat")
