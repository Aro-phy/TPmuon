#ifndef READTREE_H
#define READTREE_H

#include <iostream>
#include "UCTMFileReader.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TTree.h"
#include "TGraph.h"
#include "TFile.h"
#include "vector"
#include "TString.h"

using namespace std;


class ReadTree{
public:
	ReadTree();
	~ReadTree();

  void Begin();
  void End();
  void Process(UCTMEvent* evt);
	int minindex;

  double m_threshold;

	double m_mymin;
	double m_mymax;

	TFile MyTreeFile;

	TTree *mytree;
	TGraph* graph;
	TFile *myfile;
	TString GraphTitle;


	// Declaration of leaf types
	Int_t           Index;
	Int_t           Time;
	Int_t           Size;
	Double_t        SamplingTime;
	Double_t        Gain;
	vector<short>   *Data;
	Double_t        MinPosition;


	TBranch        *b_Index;   //!
	TBranch        *b_Time;   //!
	TBranch        *b_Size;   //!
	TBranch        *b_SamplingTime;   //!
	TBranch        *b_Gain;   //!
	TBranch        *b_Data;   //!
	TBranch        *b_MinPosition;   //!

/*	int m_myindex;
	int m_mytime;
	int m_mysize;
	double m_mygain;
	double m_mysamplingtime;
	std::vector<short> m_mydata;

	double m_MinPosition;*/

private:
  int nEvt;
	int nEventDisplay;
	int Nbins;
};

#endif
