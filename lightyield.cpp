#include "lightyield.hpp"

#include <fstream>
#include <iostream>

#include <libgen.h>
#include <string.h>

#include "TAxis.h"


/***** Class LYStandard Function Definitions *****/

LYStandard::LYStandard(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data) :
	name(name),
	gammaData(gamma_data),
	gammaGraph(NULL),
	PLData(pl_data),
	PLGraph(NULL),
	norm_coeff(1.0),
	is_normalized(kFALSE) {
		
}

LYStandard::~LYStandard() {
	delete gammaData;
	delete gammaGraph;
	delete PLData;
	delete PLGraph;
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
	
	std::cout << "Creating new PLGraph!!!" << std::endl;
	
	Long64_t datasize = PLData->GetEntries();
	
	std::cout << "Value of PLGraph is: " << PLGraph << std::endl;
	
	delete PLGraph;
	PLGraph = new TGraph(datasize);
	
	// Step through PLData and find each set of values to fill into the gamma graph
	Double_t wavelength, counts;
	PLData->SetBranchAddress("wavelength", &wavelength);
	PLData->SetBranchAddress("counts", &counts);
	
	std::cout << "Value of is_normalized for PLGraph is: " << is_normalized << std::endl;
	std::cout << "Value of norm_coeff is: " << norm_coeff << std::endl;
	
	for (int i = 0; i < datasize; i++) {
		PLData->GetEntry(i);
		if (is_normalized == kFALSE) {
			PLGraph->SetPoint(i, wavelength, counts);
		} else {
			PLGraph->SetPoint(i, wavelength, counts * norm_coeff);
		}
	}
	PLData->ResetBranchAddresses();
	
	return 0;
}

Int_t LYStandard::NormalizePLGraph() {
	
	std::cout << "Normalizing PLGraph!!!" << std::endl;
	
	/*
	if (PLGraph == NULL) {
		CreateNewPLGraph();
	}
	*/
	
	if (is_normalized == kTRUE) {
		return 0;
	}
	
	Double_t prev_x, prev_y;
	PLGraph->GetPoint(0, prev_x, prev_y);
	
	Double_t min = prev_y;
	Double_t max = prev_y;
	Double_t area = 0.0;
	
	for (Int_t i = 1; i < PLGraph->GetN(); i++) {
		
		Double_t curr_x, curr_y;
		PLGraph->GetPoint(i, curr_x, curr_y);
		
		if (curr_y < min) {
			min = curr_y;
		}
		if (curr_y > max) {
			max = curr_y;
		}
		
		area += (curr_x - prev_x) * ((prev_y + curr_y) / 2);
		
		prev_x = curr_x;
		prev_y = curr_y;
		
	}
	
	norm_coeff = 1.0 / area;
	is_normalized = kTRUE;
	
	std::cout << "Normalization coefficient is: " << norm_coeff << std::endl;
	
	return 0;
}


/***** Class LYSample Function Definitions *****/

LYSample::LYSample(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYStandard *standard) :
	LYStandard(name, gamma_data, pl_data),
	standard(standard) {
		
	}

LYSample::~LYSample() {
	
}


/***** Class LightYieldPlot Function Definitions *****/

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
	pad(pad),
	gamma_plot_x_axis_title("Channel"),
	gamma_plot_y_axis_title("Counts"),
	pl_plot_x_axis_title("Wavelength (nm)"),
	pl_plot_y_axis_title("Counts"),
	active_plot(LYPLOT_NONE),
	gamma_plot_needs_update(kFALSE),
	pl_plot_needs_update(kFALSE),
	gamma_plot_x_min(NAN), gamma_plot_x_max(NAN), gamma_plot_y_min(NAN), gamma_plot_y_max(NAN),
	pl_plot_x_min(NAN), pl_plot_x_max(NAN), pl_plot_y_min(NAN), pl_plot_y_max(NAN) {
	
	if (fm != NULL) {
		gamma_plot_format = fm->HistFormat1D();
		pl_plot_format = fm->HistFormat1D();
	} else {
		gamma_plot_format = FormatManager::DefaultHistFormat1D();
		pl_plot_format = FormatManager::DefaultHistFormat1D();
	}
		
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

void LightYieldPlot::SetGammaPlotXMin(Double_t value) {
	gamma_plot_x_min = value;
	gamma_plot_needs_update = kTRUE;
	DrawActive();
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
	
	gamma_plot_needs_update = kFALSE;
	
	delete gamma_plot;
	gamma_plot = new TMultiGraph("GammaPlot", "");		// These names are temporary
	
	for (size_t i = 0; i < standards.size(); i++) {
		if (standards[i]->gammaGraph == NULL) {
			standards[i]->CreateNewGammaGraph();
		}
		gamma_plot->Add(standards[i]->gammaGraph);
	}
	
	for (size_t i = 0; i < samples.size(); i++) {
		if (samples[i]->gammaGraph == NULL) {
			samples[i]->CreateNewGammaGraph();
		}
		gamma_plot->Add(samples[i]->gammaGraph);
	}
	
	FormatGammaPlot();
	
	
	if (isnan(gamma_plot_x_min)) {
		gamma_plot_x_min = gamma_plot->GetXaxis()->GetXmin();
	}
	if (isnan(gamma_plot_x_max)) {
		gamma_plot_x_max = gamma_plot->GetXaxis()->GetXmax();
	}
	gamma_plot->GetXaxis()->SetRangeUser(gamma_plot_x_min, gamma_plot_x_max);
	
	return 0;
}

Int_t LightYieldPlot::CreateNewPLPlot() {
	
	std::cout << "Creating new PLPLot!!!" << std::endl;
	
	delete pl_plot;
	pl_plot = new TMultiGraph("PLPlot", "");		// These names are temporary
	
	for (size_t i = 0; i < standards.size(); i++) {
		/*
		if (standards[i]->PLGraph == NULL || pl_plot_needs_update == kTRUE) {
			standards[i]->CreateNewPLGraph();
		}
		*/
		standards[i]->PLGraph = NULL;
		standards[i]->CreateNewPLGraph();
		pl_plot->Add(standards[i]->PLGraph);
	}
	
	for (size_t i = 0; i < samples.size(); i++) {
		/*
		if (samples[i]->PLGraph == NULL || pl_plot_needs_update == kTRUE) {
			samples[i]->CreateNewPLGraph();
		}
		*/
		samples[i]->PLGraph = NULL;
		samples[i]->CreateNewPLGraph();
		pl_plot->Add(samples[i]->PLGraph);
	}
	
	pl_plot_needs_update = kFALSE;
	
	FormatPLPlot();
	
	std::cout << "Finished Creating New PLPlot!!!" << std::endl;
	
	return 0;
}

void LightYieldPlot::FormatGammaPlot() {
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->gammaGraph->SetLineWidth(gamma_plot_format.lineWidth);
		standards[i]->gammaGraph->SetLineColor(gamma_plot_format.lineColor);
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->gammaGraph->SetLineWidth(gamma_plot_format.lineWidth);
		samples[i]->gammaGraph->SetLineColor(gamma_plot_format.lineColor);
	}
	
	gamma_plot->Paint("AL");
	
	// Format the X Axis
	gamma_plot->GetXaxis()->SetTitle(gamma_plot_x_axis_title.c_str());
	gamma_plot->GetXaxis()->SetDecimals(gamma_plot_format.xAxisFormat.setDecimals);
	gamma_plot->GetXaxis()->CenterTitle(gamma_plot_format.xAxisFormat.centerTitle);
	gamma_plot->GetXaxis()->SetLabelFont(gamma_plot_format.xAxisFormat.labelFont);
	gamma_plot->GetXaxis()->SetLabelSize(gamma_plot_format.xAxisFormat.labelSize);
	gamma_plot->GetYaxis()->SetLabelOffset(gamma_plot_format.xAxisFormat.labelOffset);
	gamma_plot->GetXaxis()->SetTitleFont(gamma_plot_format.xAxisFormat.titleFont);
	gamma_plot->GetXaxis()->SetTitleSize(gamma_plot_format.xAxisFormat.titleSize);
	gamma_plot->GetXaxis()->SetTitleOffset(gamma_plot_format.xAxisFormat.titleOffset);
	gamma_plot->GetXaxis()->SetNdivisions(gamma_plot_format.xAxisFormat.primaryDiv + 100*gamma_plot_format.xAxisFormat.secondaryDiv + 10000*gamma_plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	gamma_plot->GetYaxis()->SetTitle(gamma_plot_y_axis_title.c_str());
	gamma_plot->GetYaxis()->SetDecimals(gamma_plot_format.yAxisFormat.setDecimals);
	gamma_plot->GetYaxis()->CenterTitle(gamma_plot_format.yAxisFormat.centerTitle);
	gamma_plot->GetYaxis()->SetLabelFont(gamma_plot_format.yAxisFormat.labelFont);
	gamma_plot->GetYaxis()->SetLabelSize(gamma_plot_format.yAxisFormat.labelSize);
	gamma_plot->GetYaxis()->SetLabelOffset(gamma_plot_format.yAxisFormat.labelOffset);
	gamma_plot->GetYaxis()->SetTitleFont(gamma_plot_format.yAxisFormat.titleFont);
	gamma_plot->GetYaxis()->SetTitleSize(gamma_plot_format.yAxisFormat.titleSize);
	gamma_plot->GetYaxis()->SetTitleOffset(gamma_plot_format.yAxisFormat.titleOffset);
	gamma_plot->GetYaxis()->SetNdivisions(gamma_plot_format.yAxisFormat.primaryDiv + 100*gamma_plot_format.yAxisFormat.secondaryDiv + 10000*gamma_plot_format.yAxisFormat.tertiaryDiv, kTRUE);
	
}

void LightYieldPlot::FormatPLPlot() {
	
	std::cout << "Formatting PLPLot!!!" << std::endl;
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->PLGraph->SetLineWidth(pl_plot_format.lineWidth);
		standards[i]->PLGraph->SetLineColor(pl_plot_format.lineColor);
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->PLGraph->SetLineWidth(pl_plot_format.lineWidth);
		samples[i]->PLGraph->SetLineColor(pl_plot_format.lineColor);
	}
	
	pl_plot->Paint("AL");
	
	// Format the X Axis
	pl_plot->GetXaxis()->SetTitle(pl_plot_x_axis_title.c_str());
	pl_plot->GetXaxis()->SetDecimals(pl_plot_format.xAxisFormat.setDecimals);
	pl_plot->GetXaxis()->CenterTitle(pl_plot_format.xAxisFormat.centerTitle);
	pl_plot->GetXaxis()->SetLabelFont(pl_plot_format.xAxisFormat.labelFont);
	pl_plot->GetXaxis()->SetLabelSize(pl_plot_format.xAxisFormat.labelSize);
	pl_plot->GetYaxis()->SetLabelOffset(pl_plot_format.xAxisFormat.labelOffset);
	pl_plot->GetXaxis()->SetTitleFont(pl_plot_format.xAxisFormat.titleFont);
	pl_plot->GetXaxis()->SetTitleSize(pl_plot_format.xAxisFormat.titleSize);
	pl_plot->GetXaxis()->SetTitleOffset(pl_plot_format.xAxisFormat.titleOffset);
	pl_plot->GetXaxis()->SetNdivisions(pl_plot_format.xAxisFormat.primaryDiv + 100*pl_plot_format.xAxisFormat.secondaryDiv + 10000*pl_plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	pl_plot->GetYaxis()->SetTitle(pl_plot_y_axis_title.c_str());
	pl_plot->GetYaxis()->SetDecimals(pl_plot_format.yAxisFormat.setDecimals);
	pl_plot->GetYaxis()->CenterTitle(pl_plot_format.yAxisFormat.centerTitle);
	pl_plot->GetYaxis()->SetLabelFont(pl_plot_format.yAxisFormat.labelFont);
	pl_plot->GetYaxis()->SetLabelSize(pl_plot_format.yAxisFormat.labelSize);
	pl_plot->GetYaxis()->SetLabelOffset(pl_plot_format.yAxisFormat.labelOffset);
	pl_plot->GetYaxis()->SetTitleFont(pl_plot_format.yAxisFormat.titleFont);
	pl_plot->GetYaxis()->SetTitleSize(pl_plot_format.yAxisFormat.titleSize);
	pl_plot->GetYaxis()->SetTitleOffset(pl_plot_format.yAxisFormat.titleOffset);
	pl_plot->GetYaxis()->SetNdivisions(pl_plot_format.yAxisFormat.primaryDiv + 100*pl_plot_format.yAxisFormat.secondaryDiv + 10000*pl_plot_format.yAxisFormat.tertiaryDiv, kTRUE);
	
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

void LightYieldPlot::DrawGammaPlot() {
	
	std::cout << "Drawing GammaPlot!!!" << std::endl;
	
	if (gamma_plot == NULL || gamma_plot_needs_update == kTRUE) {
		CreateNewGammaPlot();
	}
	
	active_plot = LYPLOT_GAMMA;
	gamma_plot->Draw("AL");
}

void LightYieldPlot::DrawPLPlot() {
	
	std::cout << "Drawing PLPlot!!!" << std::endl;
	
	std::cout << "Value of pl_plot: " << pl_plot << std::endl;
	std::cout << "Value of pl_plot_needs_update:" << pl_plot_needs_update << std::endl;
	
	if (pl_plot == NULL || pl_plot_needs_update == kTRUE) {
		CreateNewPLPlot();
	}
	
	active_plot = LYPLOT_PL;
	pl_plot->Draw("AL");
	
	std::cout << "Finsihed Drawing PLPlot!!!" << std::endl;
}

void LightYieldPlot::DrawActive() {
	
	std::cout << "Drawing Active!!!" << std::endl;
	
	if (active_plot == LYPLOT_GAMMA && gamma_plot_needs_update == kTRUE) {
		DrawGammaPlot();
	} else if (active_plot == LYPLOT_PL && pl_plot_needs_update == kTRUE) {
		DrawPLPlot();
	}
}

Int_t LightYieldPlot::NormalizePLPlot() {
	
	std::cout << "Normalizing PLPlot!!!" << std::endl;
	
	std::cout << "Value of pl_plot: " << pl_plot << std::endl;
	std::cout << "Value of pl_plot_needs_update: " << pl_plot_needs_update << std::endl;
	std::cout << "Value of active_plot is: " << active_plot << std::endl;
	
	pl_plot_y_axis_title = "Intensity (arb. units)";
	
	if (pl_plot == NULL || pl_plot_needs_update == kTRUE) {
		CreateNewPLPlot();
	}
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->NormalizePLGraph();
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->NormalizePLGraph();
	}
	
	pl_plot_needs_update = kTRUE;
	DrawActive();
	
	std::cout << "Finsihed Normalizing PLPlot!!!" << std::endl;
	
	return 0;
}