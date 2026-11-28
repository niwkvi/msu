import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

data1 = pd.read_csv('table1.csv', delimiter=',')
data2 = pd.read_csv('table2.csv', delimiter=',')

x1 = np.array(data1['size'])
y1 = np.array(data1['density'])
z1 = np.array(data1['avgTime'])

x2 = np.array(data2['size'])
y2 = np.array(data2['density'])
z2 = np.array(data2['avgTime'])

fig = plt.figure()
ax = fig.add_subplot(projection='3d')
ax.plot(x1, y1, z1, color='red', label='Dijkstra')
ax.plot(x2, y2, z2, color='green', label='DijkstraOpt')
ax.set_xlabel('size')
ax.set_ylabel('density')
ax.set_zlabel('avg time, ms')
ax.legend()
plt.savefig('Tables/time_3d.png')
plt.show()
