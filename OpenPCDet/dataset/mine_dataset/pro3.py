import os 

txtname = os.listdir('./bin')
txtname = [txtname[i][:-4] for i in range(len(txtname))]
print(len(txtname))
datadir = ['./data1','./data2','./data3']
num=0
for dd in datadir:
    txtlist = os.listdir(dd)
    for j in range(1, len(txtlist)+1):
        if dd[2:] + '_' + str(j) in txtname:
            with open(dd+'/'+'txt' + str(j) + '.txt', 'r') as f:
                con = f.read()
            with open('./txt/'+dd[2:] + '_' + str(j) + '.txt', 'w') as f:
                f.write(con)
            num = num+1
        else:
            print(dd[2:] + '_' + str(j))
print(num)