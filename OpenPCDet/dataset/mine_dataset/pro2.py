import os 
import numpy as np

dir = './bin'

bin_files = os.listdir(dir)
for bin in bin_files:
    if bin.endswith('.bin'):
        with open(os.path.join(dir, bin), 'rb') as f:
            data = np.fromfile(f, dtype=np.float32)
        npy_filename = os.path.splitext(bin)[0] + ".npy"
        npy_path = os.path.join('./npy', npy_filename)
        np.save(npy_path, data)
    else:
        print('error')