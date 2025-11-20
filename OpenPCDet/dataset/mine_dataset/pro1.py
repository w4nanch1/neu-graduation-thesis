import os 
import numpy as np

path = './txt'

trainDir = './training'
testDir = './testing'
labelDir = './label_2'

if not os.path.exists(trainDir):
    os.makedirs(trainDir)
if not os.path.exists(testDir):
    os.makedirs(testDir)
if not os.path.exists(labelDir):
    os.makedirs(labelDir)

filename = os.listdir(path)
# print(len(filename))
trainNum = len(filename) // 5 * 4
testNum = len(filename) - trainNum
# print(trainNum, testNum)
trainlist = filename[:trainNum]
testlist = filename[trainNum:]
print(len(trainlist), len(testlist), len(filename))

with open('./train.txt', 'w') as f:
    for i in range(len(trainlist)):
        if i != len(trainlist) - 1:
            f.write(trainlist[i][:-4] + '\n')
        else:
            f.write(trainlist[i][:-4])
with open('./test.txt', 'w') as f:
    for i in range(len(testlist)):
        if i != len(testlist) - 1:
            f.write(testlist[i][:-4] + '\n')
        else:
            f.write(testlist[i][:-4])

# 分割train 和 test
for j in range(len(filename)):
    with open(os.path.join(path, filename[j]), 'rb') as f:
        content = f.read()
    if filename[j] in trainlist:
        with open(os.path.join(trainDir, filename[j]), 'wb') as f:
            f.write(content)
    else:
        with open(os.path.join(testDir, filename[j]), 'wb') as f:
            f.write(content)

# # 分割label
# for k in range(len(filename)):
#     if filename[k] in trainlist:
#         with open(os.path.join('./labels/', filename[k][:-4] + '.txt'), 'r') as f:
#             content = f.readlines()
#         new_lines = []
#         for line in content:
#             parts = line.split()
#             parts[13], parts[12], parts[11], parts[8], parts[9], parts[10] = \
#                 parts[8], parts[9], parts[10], parts[11], parts[12], parts[13]
#             new_line = ' '.join(parts)+'\n'
#             new_lines.append(new_line)
#         with open(os.path.join(labelDir, filename[k][:-4] + '.txt'), 'w') as f:
#             f.writelines(new_lines)


for k in range(len(filename)):
    with open(os.path.join('./labels/', filename[k][:-4] + '.txt'), 'r') as f:
        content = f.readlines()
    Data = []
    for line in content:
        data = line.split()
        Data.append(' '.join([data[11], data[12], data[13], \
                            data[10], data[9], data[8], data[14], data[0]]) + '\n')
    if filename[k][:-4] + '.txt' in trainlist:
        with open(os.path.join(labelDir, 'train', filename[k][:-4] + '.txt'), 'w') as f:
            f.writelines(Data)
    else:
        with open(os.path.join(labelDir, 'test', filename[k][:-4] + '.txt'), 'w') as f:
            f.writelines(Data)
