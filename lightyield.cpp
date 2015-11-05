#include "lightyield.hpp"

#include <fstream>
#include <iostream>

#include <libgen.h>
#include <string.h>


LYStandard::LYStandard(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data) :
	name(name),
	gammaData(gamma_data),
	gammaGraph(NULL),
	PLData(pl_data),
	PLGraph(NULL) {
		
}

LYStandard::~LYStandard() {
	delete gammaData;
	delete gammaGraph;
	delete PLData;
	delete PLGraph;
}

void LYStandard::DrawGammaGraph() {
	
	if (gammaGraph == NULL) {
		CreateNewGammaGraph();
	}
	
	gammaGraph->Draw();
}

void LYStandard::DrawPLGraph() {
	
	if (PLGraph == NULL) {
		CreateNewPLGraph();
	}
	
	PLGraph->Draw();
}

Int_t LYStandard::CreateNewGammaGraph() {
	
	Long64_t datasize = gammaData->GetEntries();
	
	delete gammaGraph;
	gammaGraph = new TGraph(datasize);
	
	// Step through gammaData and find each set of values to fill into the gamma graph
	Double_t channel, counts;
	gammaData->SetBranchAddress("channel", &channel);
	gammaData->SetBranchAddress("counts", &counts);
	
	for (int i = 0; i < datasize; i++) {
		gammaData->GetEntry(i);
		gammaGraph->SetPoint(i, channel, counts);
	}
	gammaData->ResetBranchAddresses();
	
	
	
	
	
	return 0;
}

Int_t LYStandard::CreateNewPLGraph() {
	
	Long64_t datasize = PLData->GetEntries();
	
	delete PLGraph;
	PLGraph = new TGraph(datasize);
	
	// Step through PLData and find each set of values to fill into the gamma graph
	Double_t wavelength, counts;
	PLData->SetBranchAddress("wavelength", &wavelength);
	PLData->SetBranchAddress("counts", &counts);
	
	for (int i = 0; i < datasize; i++) {
		PLData->GetEntry(i);
		PLGraph->SetPoint(i, wavelength, counts);
	}
	PLData->ResetBranchAddresses();
	
	
	
	
	
	return 0;
}

LYSample::LYSample(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYStandard *standard) :
	LYStandard(name, gamma_data, pl_data),
	standard(standard) {
		
	}

LYSample::~LYSample() {
	
}


LightYieldPlot::LightYieldPlot(TPad *pad, FormatManager *fm) :
	gamma_plot(NULL),
	pl_plot(NULL),
	gamma_file_read_format("channel:energy:counts"),
	gamma_file_delim(','),
	gamma_file_skiplines(7),
	pl_file_read_format("wavelength:counts"),
	pl_file_delim('	'),
	pl_file_skiplines(4),
	format_manager(fm),
	pad(pad) {
	
	/*
	gamma_plot = new TMultiGraph();
	pl_plot = new TMultiGraph();
	*/
}

LightYieldPlot::~LightYieldPlot() {
	delete gamma_plot;
	delete pl_plot;
	for (size_t i = 0; i < standards.size(); i++) {
		delete standards[i];
	}
	for (size_t i = 0; i < samples.size(); i++) {
		delete samples[i];
	}
}

TNtupleD *LightYieldPlot::ReadDataFromGammaFile(const char *name, const char *path) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < gamma_file_skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	std::string dataname = std::string(name);
	dataname.append("_gammafile");
	
	TNtupleD *data = new TNtupleD(dataname.c_str(), dataname.c_str(), gamma_file_read_format.c_str());
	data->ReadStream(input, NULL, gamma_file_delim);
	
	std::cout << "Finished Reading File: " << path << std::endl;
	
	return data;
}

TNtupleD *LightYieldPlot::ReadDataFromPLFile(const char *name, const char *path) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < pl_file_skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	std::string dataname = std::string(name);
	dataname.append("_plfile");
	
	TNtupleD *data = new TNtupleD(dataname.c_str(), dataname.c_str(), pl_file_read_format.c_str());
	data->ReadStream(input, NULL, pl_file_delim);
	
	std::cout << "Finished Reading File: " << path << std::endl;
	
	return data;
}

Int_t LightYieldPlot::CreateNewGammaPlot() {
	
	std::cout << "Creating new gamma plot!" << std::endl;
	
	delete gamma_plot;
	gamma_plot = new TMultiGraph("GammaPlot", "GammaPlot");		// These names are temporary
	
	for (size_t i = 0; i < standards.size(); i++) {
		std::cout << "Adding standards[" << i << "] to gamma_plot" << std::endl;
		
		if (standards[i]->gammaGraph == NULL) {
			standards[i]->CreateNewGammaGraph();
		}
		
		gamma_plot->Add(standards[i]->gammaGraph);
	}
	for (size_t i = 0; i < samples.size(); i++) {
		std::cout << "Adding samples[" << i << "] to gamma_plot" << std::endl;
		
		if (samples[i]->gammaGraph == NULL) {
			samples[i]->CreateNewGammaGraph();
		}
		
		gamma_plot->Add(samples[i]->gammaGraph);
	}
	
	return 0;
}

Int_t LightYieldPlot::ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	standards.push_back(new LYStandard(name, gamma_data, pl_data));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, size_t std_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	samples.push_back(new LYSample(name, gamma_data, pl_data, standards[std_index]));
	
	return 0;
}

void LightYieldPlot::DrawGammaGraphs() {
	
	pad->Clear();
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->DrawGammaGraph();
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->DrawGammaGraph();
	}
}

void LightYieldPlot::DrawPLGraphs() {
	
	pad->Clear();
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->DrawPLGraph();
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->DrawPLGraph();
	}
}

void LightYieldPlot::DrawGammaPlot() {
	
	std::cout << "Value of gamma_plot is: " << gamma_plot << std::endl;
	
	if (gamma_plot == NULL) {
		CreateNewGammaPlot();
	}
	
	std::cout << "Number of graphs to be drawn: " << gamma_plot->GetListOfGraphs()->GetSize() << std::endl;
	
	gamma_plot->Paint();
	gamma_plot->Draw("AL");
}