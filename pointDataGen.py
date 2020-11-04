import random

from argparse import ArgumentParser

def writeToDisplay(count,valMin,valMax):
    cppPattern='{{{:>5.2f}f,{:>5.2f}f,{:>5.2f}f,{:>8.2f}f}},'

    for _ in range(count):
    
        x = random.uniform(-1.,1.)
        y = random.uniform(-1.,1.)
        z = random.uniform(-1.,1.)
        t = random.uniform(valMin,valMax)
        
        print(cppPattern.format(x,y,z,t))
        
        
def writeToFile(path,count,valMin,valMax):

    linePattern = '{:>5.2f}  {:>5.2f}  {:>5.2f}  {:>8.2f}\n'
    with open(path,'w') as outFile:
        
        outFile.write(f'{valMin} {valMax}\n')

        for _ in range(count):
    
            x = random.uniform(-1.,1.)
            y = random.uniform(-1.,1.)
            z = random.uniform(-1.,1.)
            t = random.uniform(valMin,valMax)
            
            outFile.write(linePattern.format(x,y,z,t))

if __name__=='__main__':

    prsr = ArgumentParser('Generate input for dataset')
    prsr.add_argument('--count',type=int,default=100,help='Number of samples to generate')
    prsr.add_argument('--min',type=float,default=0.,help='Min value; should be greater than zero')
    prsr.add_argument('--max',type=float,default=200.,help='Max value of range')
    prsr.add_argument('--file',type=str,default=None,help='output file')
    args=prsr.parse_args()
    
    random.seed()
    
    if args.file is None:
        writeToDisplay(args.count,args.min,args.max)
    else:
        writeToFile(args.file,args.count,args.min,args.max)