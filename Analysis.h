#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <iostream>
#include <vector>
#include <fstream>
#include "UCTMFileReader.h"
#include "TFile.h"
#include "TTree.h"
#include "TGraph.h"
#include "TH1D.h"
#include "TCanvas.h"

using namespace std;

class Analysis{
public:
  Analysis();
  ~Analysis();

  void Begin();
  void End();
  void Process(UCTMEvent* evt);

private:
  // Counters / display
  int nEvt;
  int nEventDisplay;

  // Threshold (mV)
  double seuil;

  // ROOT objects
  TFile*  myfile;
  TTree*  mytree;
  TGraph* graph;

  // Variable linked to the "delta_t" branch
  double m_deltat;

  // Variables used in Process
  double Tmin;
  double Tmax;
  double dt;

  std::ofstream fichier_dt;
};

#endif
