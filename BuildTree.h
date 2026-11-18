#ifndef BUILDTREE_H
#define BUILDTREE_H

#include <iostream>
#include "UCTMFileReader.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TTree.h"
#include "TGraph.h"
#include "TFile.h"
#include "TString.h"

class BuildTree{
public:
	BuildTree();
	~BuildTree();

  void Begin();
  void End();
  void Process(UCTMEvent* evt);
	int minindex;

  double m_threshold;

	double m_mymin;
	double m_mymax;

  TString GraphTitle;

	TTree *mytree;
	TGraph* graph;
	TFile *myfile;

	int m_myindex;
	int m_mytime;
	int m_mysize;
	double m_mygain;
	double m_mysamplingtime;
	std::vector<short> m_mydata;
//	short* m_mydata;

	double m_MinPosition;

private:
  int nEvt;
	int nEventDisplay;
};

#endif
