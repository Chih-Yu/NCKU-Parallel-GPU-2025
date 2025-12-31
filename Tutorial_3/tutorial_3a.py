import matplotlib.pyplot as plt

# 讀取數據
with open("tutorial_3b.txt", "r") as file:  # 替換成你的 txt 文件名
    data = file.readlines()

# 轉換數據為數值類型
data = [float(line.strip()) for line in data if line.strip()]

# 繪製折線圖
plt.figure(figsize=(10, 5))
plt.plot(data, marker='o', linestyle='-')
plt.xlabel("Index")
plt.ylabel("Value")
plt.title("Line Plot from TXT Data")
plt.grid()

# 顯示圖表
plt.show()

