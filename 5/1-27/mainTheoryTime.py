import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

data1 = pd.read_csv("table1.csv", delimiter=",")
data2 = pd.read_csv("table2.csv", delimiter=",")

# Время, деленное на теоретическую сложность: горизонтальная линия подтверждает оценку
plt.plot(
    data1["size"],
    data1["time"] / (data1["size"] * data1["size"] + data1["edges"]),
    color="red",
    label="Dijkstra: time / (V² + E)",
)
plt.plot(
    data2["size"],
    data2["time"] / (data2["edges"] * np.log(data2["size"])),
    color="green",
    label="DijkstraOpt: time / (E log V)",
)
plt.xlabel("size")
plt.ylabel("time / complexity")
plt.legend()
plt.savefig("Tables/theory_time.png")
plt.show()
