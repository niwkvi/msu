import matplotlib.pyplot as plt
import pandas as pd

data1 = pd.read_csv("table1.csv", delimiter=",")
data2 = pd.read_csv("table2.csv", delimiter=",")

plt.plot(data1["size"], data1["avgTime"], color="red", label="Dijkstra")
plt.plot(data2["size"], data2["avgTime"], color="green", label="DijkstraOpt")
plt.xlabel("size")
plt.ylabel("avg time, ms")
plt.legend()
plt.savefig("Tables/avg_time_vs_size.png")
plt.show()
