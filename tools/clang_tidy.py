"""Запускает clang-tidy для переданных файлов, на macOS подставляет путь к SDK с системными заголовками."""

import os
import subprocess
import sys

env = dict(os.environ)
if sys.platform == "darwin" and "SDKROOT" not in env:
    env["SDKROOT"] = subprocess.run(["xcrun", "--show-sdk-path"], capture_output=True, text=True).stdout.strip()

sys.exit(subprocess.run(["clang-tidy", "--quiet", *sys.argv[1:]], env=env).returncode)
