#include "Analysis.h"
#include <vector>

///////////////////////////////////////////////////////
Analysis::Analysis()
///////////////////////////////////////////////////////
{;}

///////////////////////////////////////////////////////
Analysis::~Analysis()
///////////////////////////////////////////////////////
{;}

void Analysis::Begin()
{
// Things to do before the event loop (open file, objects initialization...)
nEvt = 0;

// Possibility to display fully one chosen event
nEventDisplay = 2;

seuil = -50. ;//threshold to keep event, in mV

myfile = new TFile("MyTree.root","recreate");

mytree = new TTree("mytree","");

graph = new TGraph;

mytree->Branch("delta_t", &dt);

Tmin = 0;
Tmax = 0;

fichier_dt.open("delta_t.txt");                                            // <-- AJOUT
fichier_dt << "# delta_t (us), seuil = " << seuil << " mV" << std::endl;   // <-- AJOUT


}

void Analysis::End()
{

// Things to do after the event loop (save data, close file, print plots, free memory...)

if (nEvt % 1000 == 0) std::cout << nEvt << " events processed" << std::endl;

TCanvas *c1;
c1 = new TCanvas("c1","Basic Variables Checks",250,10,600,480);


mytree->Write();

// Drawing variables stored in the Tree to check everything is fine

c1->cd();

int Nbins = 50;
TH1D *histo_delta_t = new TH1D("histo_delta_t","histo_delta_t",Nbins,Tmin,Tmax);

mytree->Draw("delta_t>>histo_delta_t");
histo_delta_t->Sumw2();
histo_delta_t->GetYaxis()->SetTitle("Events");
histo_delta_t->GetXaxis()->SetTitle("delta_t mesuré (#mus)");
histo_delta_t->SetTitle("Histogramme delta t");

histo_delta_t->Draw("PE");
c1->SaveAs("MyHisto.pdf");


myfile->Close();

fichier_dt.close();   //


}

void Analysis::Process(UCTMEvent* evt)
{
// Thing to do for each event
nEvt++;

Tmin = 0 ;
Tmax = evt->Size*evt->SamplingTime/1.E3 ;

vector<double> Data_sup_seuil;
vector<double> T;

for (int i = 0; i<evt->Size; i++){
    if (evt->Data[i]*evt->Gain < seuil) {
        Data_sup_seuil.push_back(evt->Data[i]*evt->Gain);
        T.push_back(i*evt->SamplingTime/1.E3);
    }

}

vector<double> DT;
if (T.size()>3) {
    for (int i = 1; i<T.size()-1; i++) {
    if (Data_sup_seuil[i-1]>Data_sup_seuil[i] && Data_sup_seuil[i]<Data_sup_seuil[i+1]) {
        DT.push_back(T[i]);
    }
}
}

if (DT.size()>1&& DT.size()<3 && DT[1]-DT[0]>0.012) {
    dt = DT[1]-DT[0];
    mytree->Fill();
    fichier_dt << dt << std::endl;   //
}

}
