import os 
import numpy as np

dirname = ['data1', 'data2', 'data3']
num = 0
totalvalue=[]

pointNum = []
if not os.path.exists('./mine1/bin'):
    os.makedirs('./mine1/bin')
for n in dirname:
    file = os.listdir(os.path.join('./mine1/', n))
    file = sorted(file)
    for i in range(len(file)):
        txtPath = os.path.join('./mine1/', n, file[i])
        try:
            with open(txtPath, 'r', encoding='utf-8') as f:
                data = f.readlines()
        except Exception as e:
            print('--------------error : ', file[i])
        value = []    
        for j in range(len(data)):
            datalist = data[j].strip().split()
            value.append([datalist[0], datalist[1], datalist[2], 0])
            # totalvalue.append([datalist[0], datalist[1], datalist[2]])
        outputFile = np.array(value, dtype=np.float32)
        # pointNum.append(outputFile.shape[0])
        # outputFile.tofile(os.path.join('./mine1/bin', n + '_' + file[i][3:-4] + '.bin'))
        num = num + 1
print(f'total file num is : {num}')
# pointNum = np.array(pointNum)
# print(np.max(pointNum)) 86034
# print(np.min(pointNum)) 85470
# totalvalue = np.array(totalvalue, dtype=np.float32)
# print(totalvalue.shape)



# max_values = np.amax(totalvalue, axis=0)
# min_values = np.amin(totalvalue, axis=0)
# print(max_values)
# print(min_values)