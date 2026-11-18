#include "ReadTree.h"

using namespace std;

///////////////////////////////////////////////////////
ReadTree::ReadTree()
///////////////////////////////////////////////////////
{;}

///////////////////////////////////////////////////////
ReadTree::~ReadTree()
///////////////////////////////////////////////////////
{;}

void ReadTree::Begin()
{
// Things to do before the event loop (open file, objects initialization...)
nEvt = 0;
// Possibility to display fully one chosen event if you saved Data in your reduce ntuple
nEventDisplay = 2;


TFile *MyTreeFile = TFile::Open("MyTree.root");

MyTreeFile->GetObject("mytree",mytree);


mytree->SetBranchAddress("Index", &Index, &b_Index);
mytree->SetBranchAddress("Time", &Time, &b_Time);
mytree->SetBranchAddress("Size", &Size, &b_Size);
mytree->SetBranchAddress("SamplingTime", &SamplingTime, &b_SamplingTime);
mytree->SetBranchAddress("Gain", &Gain, &b_Gain);
mytree->SetBranchAddress("Data", &Data, &b_Data);
mytree->SetBranchAddress("MinPosition", &MinPosition, &b_MinPosition);


graph = new TGraph;


/*
m_threshold = -50.; //threshold to keep event, in mV

m_mymin = 0;
m_mymax = 0;

*/


}

void ReadTree::End()
{
// Things to do after the event loop (save data, close file, print plots, free memory...)

if (nEvt % 1000 == 0) std::cout << nEvt << " events processed" << std::endl;


TCanvas *c1;
c1 = new TCanvas("c1","Basic Variables Checks",200,10,600,480);

TCanvas *c2 = new TCanvas("c2","Data",200,10,600,480);


c1->Divide(2,3);

// Re-drawing variables stored in the Tree to check nothing has changed since tree creation
// in this type of simple plotting you don't choose the binning or range

c1->cd(1);
mytree->Draw("Index");

c1->cd(2);
mytree->Draw("Time");

c1->cd(3);
mytree->Draw("Size");

c1->cd(4);
mytree->Draw("SamplingTime");

c1->cd(5);
mytree->Draw("Gain");


c1->cd(6);


GraphTitle = "Events number ";
GraphTitle += nEventDisplay;
GraphTitle += " oscillo display";

graph->Draw("AP");
graph->SetTitle(GraphTitle);
graph->GetYaxis()->SetTitle("Amplitude");
graph->GetXaxis()->SetTitle("Sampling time");
c1->SaveAs("BasicVariables_2.pdf");


c2->cd();

Nbins = 50;
// useful to declare the histo in order to choose the binning and range
// if do not specify uses defaults values
TH1D *histo_MinPosition = new TH1D("histo_MinPosition","histo_MinPosition",Nbins,m_mymin,m_mymax);

mytree->Draw("MinPosition>>histo_MinPosition");
histo_MinPosition->Sumw2();
histo_MinPosition->GetYaxis()->SetTitle("Events");
histo_MinPosition->GetXaxis()->SetTitle("min position (#mus)");
histo_MinPosition->SetTitle("Minimum Peak Position");

histo_MinPosition->Draw("PE");
c2->SaveAs("MyHisto_2.pdf");


}

void ReadTree::Process(UCTMEvent* evt)
{

// Things to do for each event

nEvt++;
// Loads the right entry number : now you can use the variables with their simple names Size, Index...
mytree->GetEntry(nEvt);
//cout << "nEvt : " << nEvt << endl;
//cout << "Index : " << Index << endl;
//cout << "Time : " << Time << endl;

if (nEvt == nEventDisplay)
{
for (int i = 0; i < Data->size(); i++)
   {graph->SetPoint(i,i*SamplingTime,(double)Data->at(i)); }
}

}
