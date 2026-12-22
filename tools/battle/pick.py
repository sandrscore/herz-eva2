import sys
print(open(sys.argv[1]).read().split('\n====\n')[int(sys.argv[2])])
