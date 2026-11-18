import numpy as np
import scipy.integrate
import scipy.stats
import matplotlib.pylab as plt
import scipy

import ROOT

Verbose = True

# ------ Turn one tree as a numpy vector and plot it
MyFile = ROOT.TFile.Open("./Rootfiles/MyTree.root","read")
MyTree = MyFile.Get("mytree")
MyData = MyTree.AsMatrix(["MinPosition"])
if (Verbose):
  print(MyData)


plt.hist(MyData)
plt.savefig("Plots/MinPosition.png")


# ------ Turn full tree as a numpy matrix (not possible because of vector branch Data)
#MyArray = MyTree.AsMatrix()
#print("Tree converted to a numpy array:\n{}\n".format(MyArray))


# ------ Turn full tree to numpy matrix at the exception of the vector branch Data

MyArray = MyTree.AsMatrix(exclude=["Data"])
if (Verbose):
  print("Read all branches except 'x':\n{}\n".format(np.squeeze(MyArray)))
