import time
import os

frames = [
    r"""
      (\_/)
      ( •_•)
      / >🍪  Ето бисквитка!
    """,
    r"""
      (\_/)
      ( •_•)
     🍪< \   
    """,
]

for i in range(10):
    os.system('cls' if os.name == 'nt' else 'clear')
    print(frames[i % 2])
    time.sleep(0.5)
