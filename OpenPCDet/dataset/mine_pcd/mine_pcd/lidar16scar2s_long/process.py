import os 
import numpy as np

def process(inputPath, outputPath):
    try:
        with open(inputPath, 'r', encoding='utf-8') as f:
            data = f.readlines()
            print(data)
    except Exception as e:
        print(f"file open error : {inputPath}")
        print(e)
    pass

file = os.listdir()
file = [file[ff] for ff in range(len(file)) if file[ff].startswith("scan")]

# for i in range(len(file)):
process('scan0/cloud_sum_filter.pcd', '1')