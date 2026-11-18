#include "Oscillo.h"
#include "TGraph.h"

///////////////////////////////////////////////////////
Oscillo::Oscillo()
///////////////////////////////////////////////////////
{;}

///////////////////////////////////////////////////////
Oscillo::~Oscillo()
///////////////////////////////////////////////////////
{;}

void Oscillo::Begin()
{
// Things to do before the event loop (open file, objects initialization...)
file = new TFile("oscillo.root","recreate");
}

void Oscillo::End()
{
// Things to do after the event loop (save data, close file, free memory...)
file->Close();
}

void Oscillo::Process(UCTMEvent* evt)
{
// Thing to do for each event
if(evt->Index>20) return;
TGraph* gr = new TGraph;
for(int i=0;i<evt->Size;i++) gr->SetPoint(i,i*evt->SamplingTime,evt->Data[i]);
gr->Write(Form("test%d",evt->Index));
}

