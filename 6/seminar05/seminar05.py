import os
import urllib.request

import numpy as np

# MNIST из хранилища TensorFlow (11 МБ), скачивается при первом запуске
MNIST_URL = "https://storage.googleapis.com/tensorflow/tf-keras-datasets/mnist.npz"


def load_data(path="data/mnist.npz"):
    if not os.path.exists(path):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        urllib.request.urlretrieve(MNIST_URL, path)
    with np.load(path, allow_pickle=True) as f:
        x_train, y_train = f["x_train"], f["y_train"]
        x_test, y_test = f["x_test"], f["y_test"]

    return (x_train, y_train), (x_test, y_test)


(x_train, y_train), (x_test, y_test) = load_data(path="data/mnist.npz")


class MyFirstClassifier:
    def __init__(self):
        self.x_train = None
        self.y_train = None

    def fit(self, x_train, y_train):
        self.x_train = (x_train.astype(np.float32) / 255.0)[:2000]
        self.y_train = y_train[:2000]

    def predict(self, x_test):
        pred_ans = []

        for pred_x in x_test.astype(np.float32) / 255.0:
            min_dist = np.inf
            ans = -1

            for x, y in zip(self.x_train, self.y_train, strict=True):
                dist = np.linalg.norm(x - pred_x)
                if dist < min_dist:
                    min_dist = dist
                    ans = y

            pred_ans.append(ans)

        return pred_ans


def accuracy_score(pred, gt):
    return np.mean(pred == gt)


cls = MyFirstClassifier()
cls.fit(x_train, y_train)
pred = cls.predict(x_test)

print(f"{accuracy_score(pred, y_test):.4f}")
