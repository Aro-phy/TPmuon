#include "BuildTree.h"

using namespace std;

///////////////////////////////////////////////////////
BuildTree::BuildTree()
///////////////////////////////////////////////////////
{;}

///////////////////////////////////////////////////////
BuildTree::~BuildTree()
///////////////////////////////////////////////////////
{;}

void BuildTree::Begin()
{
// Things to do before the event loop (open file, objects initialization...)
nEvt = 0;
// Possibility to display fully one chosen event
nEventDisplay = 2;

m_threshold = -50.; //threshold to keep event, in mV

myfile = new TFile("MyTree.root","recreate");

mytree = new TTree("mytree","");

m_mymin = 0;
m_mymax = 0;

graph = new TGraph;

mytree->Branch("Index", &m_myindex, "Index/I");
mytree->Branch("Time", &m_mytime, "Time/I");
mytree->Branch("Size", &m_mysize, "Size/I");
mytree->Branch("SamplingTime", &m_mysamplingtime, "SamplingTime/D");
mytree->Branch("Gain", &m_mygain, "Gain/D");
// if you want to keep full data in the small tree : you can remove it to gain space
mytree->Branch("Data", &m_mydata);
// however very useful to keep your built variable of interest
mytree->Branch("MinPosition", &m_MinPosition);

}

void BuildTree::End()
{
// Things to do after the event loop (save data, close file, print plots, free memory...)

if (nEvt % 1000 == 0) std::cout << nEvt << " events processed" << std::endl;

TCanvas *c1;
c1 = new TCanvas("c1","Basic Variables Checks",200,10,600,480);

TCanvas *c2 = new TCanvas("c2","Data",200,10,600,480);


myfile->cd();
mytree->Write();

// Drawing variables stored in the Tree to check everything is fine
c1->Divide(2,3);

c1->cd(1);
mytree->Draw("Index>>m_Index");

c1->cd(2);
mytree->Draw("Time>>m_Time");

c1->cd(3);
mytree->Draw("Size>>m_Size");

c1->cd(4);
mytree->Draw("SamplingTime>>m_SamplingTime");

c1->cd(5);
mytree->Draw("Gain>>m_Gain");


c1->cd(6);

GraphTitle = "Events number ";
GraphTitle += nEventDisplay;
GraphTitle += " oscillo display";

graph->Draw("AP");
graph->SetTitle(GraphTitle);
graph->GetYaxis()->SetTitle("Amplitude");
graph->GetXaxis()->SetTitle("Sampling time");
c1->SaveAs("BasicVariables.pdf");


c2->cd();

int Nbins = 50;
TH1D *histo_MinPosition = new TH1D("histo_MinPosition","histo_MinPosition",Nbins,m_mymin,m_mymax);

mytree->Draw("MinPosition>>histo_MinPosition");
histo_MinPosition->Sumw2();
histo_MinPosition->GetYaxis()->SetTitle("Events");
histo_MinPosition->GetXaxis()->SetTitle("min position (#mus)");
histo_MinPosition->SetTitle("Minimum Peak Position");

histo_MinPosition->Draw("PE");
c2->SaveAs("MyHisto.pdf");


myfile->Close();


}

void BuildTree::Process(UCTMEvent* evt)
{
// Thing to do for each event
nEvt++;

if (nEvt == nEventDisplay)
{
for(int i=0;i<evt->Size;i++)
graph->SetPoint(i,i*evt->SamplingTime,evt->Data[i]);
}

/////////////////////////// Build Delta T /////////

m_myindex=evt->Index;
m_mytime=evt->Time;
m_mysize=evt->Size;
m_mysamplingtime=evt->SamplingTime;
m_mygain=evt->Gain;

//m_mydata=evt->Data;
m_mydata.resize(evt->Size);
for (uint i = 0; i < evt->Size; i++) m_mydata[i] = evt->Data[i];

minindex = 0;

m_MinPosition = -99999;

for (int i=0;i<evt->Size;i++)
   {
   if (evt->Data[i]<evt->Data[minindex]) {minindex=i;}
   }

m_MinPosition = minindex*evt->SamplingTime/1.E3;

// possibility to debug by printing values
//cout << "m_MinPosition : " << m_MinPosition << endl;

// look for the min and max of m_MinPosition
m_mymin=0;
m_mymax=evt->Size * evt->SamplingTime/1.E3;

//cout << "data min values : " << evt->Data[minindex] << endl;
//cout << "gain values : " << evt->Gain << endl;
//cout << "min values in mV : " << evt->Data[minindex]*evt->Gain << endl;

// that is where you keep only some interesting events to speed up analysis in further stages
if (evt->Data[minindex]*evt->Gain < m_threshold) mytree->Fill();

}
