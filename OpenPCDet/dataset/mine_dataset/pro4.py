import os 
import numpy

txtfiles = os.listdir('./label_2')
txtfiles = [txtfiles[i] for i in range(len(txtfiles)) if txtfiles[i].endswith('txt')]

for txtfile in txtfiles:
    with open('./label_2/' + txtfile, 'r') as f:
        data = f.readlines()
    for line in data:
        linedata = line.split()
        if linedata[-1].endswith('support'):
            with open('./label_2/support/'+txtfile, 'a+') as f:
                f.write(line)
        elif linedata[-1].endswith('coal'):
            with open('./label_2/coal/'+txtfile, 'a+') as f:
                f.write(line)
        else:
            print('error :', txtfile)