#include "lightyield.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

#include <libgen.h>
#include <cmath>
#include <string.h>

#include "TAxis.h"


/***** Class LYStandard Function Definitions *****/

LYStandard::LYStandard(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYQEData *qe_data) :
	name(name),
	gammaData(gamma_data),
	gammaGraph(NULL),
	PLData(pl_data),
	PLGraph(NULL),
	QEData(qe_data),
	QEDataInterpolated(NULL),
	compton_edge(NULL),
	norm_coeff(1.0),
	is_normalized(kFALSE),
	pl_detection_efficiency(NAN),
	compton_edge_position(NAN),
	light_yield(NAN) {
		
}

LYStandard::~LYStandard() {
	delete gammaData;
	delete gammaGraph;
	delete PLData;
	delete PLGraph;
	delete QEDataInterpolated;
	delete compton_edge;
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
	
	// Step through PLData and find each set of values to fill into the pl graph
	Double_t wavelength, counts;
	PLData->SetBranchAddress("wavelength", &wavelength);
	PLData->SetBranchAddress("counts", &counts);
	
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
	
	return 0;
}

Int_t LYStandard::CalculatePLDetectionEfficiency() {
	
	if (is_normalized == kFALSE) {
		NormalizePLGraph();
	}
	
	if (QEDataInterpolated == NULL) {
		QEDataInterpolated = QEData->InterpolateQEData(PLData);
	}
	
	Long64_t datasize = PLData->GetEntries();
	
	Double_t prev_x, prev_pl_y, prev_qe_y, curr_x, curr_pl_y, curr_qe_y;
	PLData->SetBranchAddress("wavelength", &curr_x);
	PLData->SetBranchAddress("counts", &curr_pl_y);
	QEDataInterpolated->SetBranchAddress("efficiency", &curr_qe_y);
	Double_t result = 0.0;
	
	PLData->GetEntry(0);
	QEDataInterpolated->GetEntry(0);
	prev_x = curr_x;
	prev_pl_y = curr_pl_y;
	prev_qe_y = curr_qe_y;
	
	for (int i = 1; i < datasize; i++) {
		PLData->GetEntry(i);
		QEDataInterpolated->GetEntry(i);
		
		result += (curr_x - prev_x) * ((prev_pl_y * prev_qe_y + curr_pl_y * curr_qe_y) / 2) * norm_coeff / 100;
		
		prev_x = curr_x;
		prev_pl_y = curr_pl_y;
		prev_qe_y = curr_qe_y;
		
	}
	
	PLData->ResetBranchAddresses();
	QEDataInterpolated->ResetBranchAddresses();
	
	pl_detection_efficiency = result;
	
	return 0;
}

Int_t LYStandard::FindComptonEdgePosition(Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess) {
	
	delete compton_edge;
	
	std::string compton_edge_name = name;
	compton_edge_name.append("_comptonedge");
	
	compton_edge = new TF1(compton_edge_name.c_str(), "[0] + [1] * ROOT::Math::erfc(1/[2] * (x - [3]))", fit_start, fit_end);
	compton_edge->SetParNames("Constant1", "Constant2", "Sigma", "Position");
	compton_edge->SetParameter(2, edge_width_guess);
	compton_edge->SetParameter(3, edge_pos_guess);
	
	Double_t par[4];
	gammaGraph->Fit(compton_edge, "RN");
	compton_edge->GetParameters(&par[0]);
	
	compton_edge_position = par[3];
	
	std::cout << "Position of the Compton Edge is: " << compton_edge_position << std::endl;
	
	return 0;
}


/***** Class LYSample Function Definitions *****/

LYSample::LYSample(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYQEData *qe_data, LYStandard *standard) :
	LYStandard(name, gamma_data, pl_data, qe_data),
	standard(standard) {
		
	}

LYSample::~LYSample() {
	
}

Double_t LYSample::LightYield() {
	
	if (standard == NULL || std::isnan(standard->compton_edge_position) || std::isnan(compton_edge_position) || std::isnan(pl_detection_efficiency) || std::isnan(standard->pl_detection_efficiency) || std::isnan(standard->light_yield)) {
		return NAN;
	}
	
	Double_t correction_factor = standard->pl_detection_efficiency / pl_detection_efficiency;
	
	return compton_edge_position / standard->compton_edge_position * correction_factor * standard->light_yield;
}


/***** Class LYQEData Function Definitions *****/

LYQEData::LYQEData(const char *name, TNtupleD *qe_data) :
	name(name),
	QEData(qe_data),
	QEGraph(NULL) {
		
}

LYQEData::~LYQEData() {
	delete QEData;
	delete QEGraph;
}

Int_t LYQEData::CreateNewQEGraph() {
	
	Long64_t datasize = QEData->GetEntries();
	
	delete QEGraph;
	QEGraph = new TGraph(datasize);
	
	// Step through QEData and find each set of values to fill into the QE graph
	Double_t wavelength, efficiency;
	QEData->SetBranchAddress("wavelength", &wavelength);
	QEData->SetBranchAddress("efficiency", &efficiency);
	
	for (int i = 0; i < datasize; i++) {
		QEData->GetEntry(i);
		QEGraph->SetPoint(i, wavelength, efficiency);
	}
	QEData->ResetBranchAddresses();
	
	return 0;
}

TNtupleD *LYQEData::InterpolateQEData(TNtupleD *PLData) {
	
	Long64_t qe_size = QEData->GetEntries();
	
	// Step through QEData and find each set of x & y values
	Double_t xvals[qe_size], yvals[qe_size];
	Double_t wavelength, efficiency;
	QEData->SetBranchAddress("wavelength", &wavelength);
	QEData->SetBranchAddress("efficiency", &efficiency);
	for (int i = 0; i < qe_size; i++) {
		QEData->GetEntry(i);
		xvals[i] = wavelength;
		yvals[i] = efficiency;
	}
	QEData->ResetBranchAddresses();
	
	ROOT::Math::Interpolator interp(qe_size, ROOT::Math::Interpolation::kLINEAR);
	
	interp.SetData(qe_size, xvals, yvals);
	
	std::string interp_name = name;
	interp_name.append("_interpolated");
	
	TNtupleD *QEDataInterpolated = new TNtupleD(interp_name.c_str(), interp_name.c_str(), "wavelength:efficiency");
	
	Long64_t pl_size = PLData->GetEntries();
	PLData->SetBranchAddress("wavelength", &wavelength);
	for (int i = 0; i < pl_size; i++) {
		PLData->GetEntry(i);
		
		QEDataInterpolated->Fill(wavelength, interp.Eval(wavelength));
		
	}
	PLData->ResetBranchAddresses();
		
	return QEDataInterpolated;
}
	


/***** Class LightYieldPlot Function Definitions *****/

LightYieldPlot::LightYieldPlot(TPad *pad, FormatManager *fm) :
	gamma_plot(NULL),
	pl_plot(NULL),
	qe_plot(NULL),
	gamma_file_read_format("channel:energy:counts"),
	gamma_file_delim(','),
	gamma_file_skiplines(7),
	pl_file_read_format("wavelength:counts"),
	pl_file_delim('	'),
	pl_file_skiplines(4),
	qe_file_read_format("wavelength:efficiency"),
	qe_file_delim(','),
	qe_file_skiplines(1),
	format_manager(fm),
	pad(pad),
	gamma_plot_x_axis_title("Channel"),
	gamma_plot_y_axis_title("Counts"),
	pl_plot_x_axis_title("Wavelength (nm)"),
	pl_plot_y_axis_title("Counts"),
	qe_plot_x_axis_title("Wavelength (nm)"),
	qe_plot_y_axis_title("Efficiency"),
	active_plot(LYPLOT_NONE),
	gamma_plot_status(LYPLOT_NULL), pl_plot_status(LYPLOT_NULL), qe_plot_status(LYPLOT_NULL),
	gamma_plot_x_min(NAN), gamma_plot_x_max(NAN), gamma_plot_y_min(NAN), gamma_plot_y_max(NAN),
	pl_plot_x_min(NAN), pl_plot_x_max(NAN), pl_plot_y_min(NAN), pl_plot_y_max(NAN),
	qe_plot_x_min(NAN), qe_plot_x_max(NAN), qe_plot_y_min(NAN), qe_plot_y_max(NAN) {
	
	if (fm != NULL) {
		gamma_plot_format = fm->HistFormat1D();
		pl_plot_format = fm->HistFormat1D();
		qe_plot_format = fm->HistFormat1D();
	} else {
		gamma_plot_format = FormatManager::DefaultHistFormat1D();
		pl_plot_format = FormatManager::DefaultHistFormat1D();
		qe_plot_format = FormatManager::DefaultHistFormat1D();
	}
		
}

LightYieldPlot::~LightYieldPlot() {
	
	if (gamma_plot != NULL) {
		delete gamma_plot;
		for (size_t i = 0; i < standards.size(); i++) {
			standards[i]->gammaGraph = NULL;
		}
		for (size_t i = 0; i < samples.size(); i++) {
			samples[i]->gammaGraph = NULL;
		}
	}
	if (pl_plot != NULL) {
		delete pl_plot;
		for (size_t i = 0; i < standards.size(); i++) {
			standards[i]->PLGraph = NULL;
		}
		for (size_t i = 0; i < samples.size(); i++) {
			samples[i]->PLGraph = NULL;
		}
	}
	
	for (size_t i = 0; i < standards.size(); i++) {
		delete standards[i];
	}
	for (size_t i = 0; i < samples.size(); i++) {
		delete samples[i];
	}
	
}

void LightYieldPlot::SetGammaPlotXMin(Double_t value) {
	gamma_plot_x_min = value;
	
	if (gamma_plot != NULL) {
		gamma_plot->GetXaxis()->SetRangeUser(gamma_plot_x_min, gamma_plot_x_max);
	}
	
	if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
		gamma_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetGammaPlotXMax(Double_t value) {
	gamma_plot_x_max = value;
	
	if (gamma_plot != NULL) {
		gamma_plot->GetXaxis()->SetRangeUser(gamma_plot_x_min, gamma_plot_x_max);
	}
	
	if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
		gamma_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}
void LightYieldPlot::SetGammaPlotYMin(Double_t value) {
	gamma_plot_y_min = value;
	
	if (gamma_plot != NULL) {
		gamma_plot->GetYaxis()->SetRangeUser(gamma_plot_y_min, gamma_plot_y_max);
	}
	
	if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
		gamma_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}
void LightYieldPlot::SetGammaPlotYMax(Double_t value) {
	gamma_plot_y_max = value;
	
	if (gamma_plot != NULL) {
		gamma_plot->GetYaxis()->SetRangeUser(gamma_plot_y_min, gamma_plot_y_max);
	}
	
	if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
		gamma_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetPLPlotXMin(Double_t value) {
	pl_plot_x_min = value;
	
	if (pl_plot != NULL) {
		pl_plot->GetXaxis()->SetRangeUser(pl_plot_x_min, pl_plot_x_max);
	}
	
	if (pl_plot_status != LYPLOT_NEEDS_UPDATE) {
		pl_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetPLPlotXMax(Double_t value) {
	pl_plot_x_max = value;
	
	if (pl_plot != NULL) {
		pl_plot->GetXaxis()->SetRangeUser(pl_plot_x_min, pl_plot_x_max);
	}
	
	if (pl_plot_status != LYPLOT_NEEDS_UPDATE) {
		pl_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetPLPlotYMin(Double_t value) {
	pl_plot_y_min = value;
	
	if (pl_plot != NULL) {
		pl_plot->GetYaxis()->SetRangeUser(pl_plot_y_min, pl_plot_y_max);
	}
	
	if (pl_plot_status != LYPLOT_NEEDS_UPDATE) {
		pl_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetPLPlotYMax(Double_t value) {
	pl_plot_y_max = value;
	
	if (pl_plot != NULL) {
		pl_plot->GetYaxis()->SetRangeUser(pl_plot_y_min, pl_plot_y_max);
	}
	
	if (pl_plot_status != LYPLOT_NEEDS_UPDATE) {
		pl_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetQEPlotXMin(Double_t value) {
	qe_plot_x_min = value;
	
	if (qe_plot != NULL) {
		qe_plot->GetXaxis()->SetRangeUser(qe_plot_x_min, qe_plot_x_max);
	}
	
	if (qe_plot_status != LYPLOT_NEEDS_UPDATE) {
		qe_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetQEPlotXMax(Double_t value) {
	qe_plot_x_max = value;
	
	if (qe_plot != NULL) {
		qe_plot->GetXaxis()->SetRangeUser(qe_plot_x_min, qe_plot_x_max);
	}
	
	if (qe_plot_status != LYPLOT_NEEDS_UPDATE) {
		qe_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetQEPlotYMin(Double_t value) {
	qe_plot_y_min = value;
	
	if (qe_plot != NULL) {
		qe_plot->GetYaxis()->SetRangeUser(qe_plot_y_min, qe_plot_y_max);
	}
	
	if (qe_plot_status != LYPLOT_NEEDS_UPDATE) {
		qe_plot_status = LYPLOT_NEEDS_REFRESH;
	}
	DrawActive();
}

void LightYieldPlot::SetQEPlotYMax(Double_t value) {
	qe_plot_y_max = value;
	
	if (qe_plot != NULL) {
		qe_plot->GetYaxis()->SetRangeUser(qe_plot_y_min, qe_plot_y_max);
	}
	
	if (qe_plot_status != LYPLOT_NEEDS_UPDATE) {
		qe_plot_status = LYPLOT_NEEDS_REFRESH;
	}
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

TNtupleD *LightYieldPlot::ReadDataFromPLFile(const char *name, const char *path, Double_t xmin, Double_t xmax) {
	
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
	
	if (std::isfinite(xmin) || std::isfinite(xmax)){
		
		std::ostringstream selection;
		
		if (std::isfinite(xmin)) {
			selection << "wavelength" << " >= " << xmin << " && ";
		}
		if (std::isfinite(xmax)) {
			selection << "wavelength" << " <= " << xmax;
		}
		
		TNtupleD *range = (TNtupleD *) data->CopyTree(selection.str().c_str());
		
		delete data;
		
		data = range;
	}
	
	return data;
}

TNtupleD *LightYieldPlot::ReadDataFromQEFile(const char *name, const char *path) {
	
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
	dataname.append("_qefile");
	
	TNtupleD *data = new TNtupleD(dataname.c_str(), dataname.c_str(), qe_file_read_format.c_str());
	data->ReadStream(input, NULL, qe_file_delim);
	
	std::cout << "Finished Reading File: " << path << std::endl;
	
	return data;
}

Int_t LightYieldPlot::CreateNewGammaPlot() {
	
	delete gamma_plot;
	gamma_plot = new TMultiGraph("GammaPlot", "");		// These names are temporary
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->gammaGraph = NULL;
		standards[i]->CreateNewGammaGraph();
		gamma_plot->Add(standards[i]->gammaGraph);
	}
	
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->gammaGraph = NULL;
		samples[i]->CreateNewGammaGraph();
		gamma_plot->Add(samples[i]->gammaGraph);
	}
	
	FormatGammaPlot();
	
	if (std::isnan(gamma_plot_x_min)) {
		gamma_plot_x_min = gamma_plot->GetXaxis()->GetXmin();
	}
	if (std::isnan(gamma_plot_x_max)) {
		gamma_plot_x_max = gamma_plot->GetXaxis()->GetXmax();
	}
	if (std::isnan(gamma_plot_y_min)) {
		gamma_plot_y_min = gamma_plot->GetYaxis()->GetXmin();
	}
	if (std::isnan(gamma_plot_y_max)) {
		gamma_plot_y_max = gamma_plot->GetYaxis()->GetXmax();
	}
	gamma_plot->GetXaxis()->SetRangeUser(gamma_plot_x_min, gamma_plot_x_max);
	gamma_plot->GetYaxis()->SetRangeUser(gamma_plot_y_min, gamma_plot_y_max);
	
	gamma_plot_status = LYPLOT_NEEDS_REFRESH;
	
	return 0;
}

Int_t LightYieldPlot::CreateNewPLPlot() {
	
	delete pl_plot;
	pl_plot = new TMultiGraph("PLPlot", "");		// These names are temporary
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->PLGraph = NULL;
		standards[i]->CreateNewPLGraph();
		pl_plot->Add(standards[i]->PLGraph);
	}
	
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->PLGraph = NULL;
		samples[i]->CreateNewPLGraph();
		pl_plot->Add(samples[i]->PLGraph);
	}
	
	FormatPLPlot();
	
	if (std::isnan(pl_plot_x_min)) {
		pl_plot_x_min = pl_plot->GetXaxis()->GetXmin();
	}
	if (std::isnan(pl_plot_x_max)) {
		pl_plot_x_max = pl_plot->GetXaxis()->GetXmax();
	}
	if (std::isnan(pl_plot_y_min)) {
		pl_plot_y_min = pl_plot->GetYaxis()->GetXmin();
	}
	if (std::isnan(pl_plot_y_max)) {
		pl_plot_y_max = pl_plot->GetYaxis()->GetXmax();
	}
	pl_plot->GetXaxis()->SetRangeUser(pl_plot_x_min, pl_plot_x_max);
	pl_plot->GetYaxis()->SetRangeUser(pl_plot_y_min, pl_plot_y_max);
	
	pl_plot_status = LYPLOT_NEEDS_REFRESH;
	
	return 0;
}

Int_t LightYieldPlot::CreateNewQEPlot() {
	
	delete qe_plot;
	qe_plot = new TMultiGraph("QEPlot", "");		// These names are temporary
	
	for (size_t i = 0; i < qe_data.size(); i++) {
		qe_data[i]->QEGraph = NULL;
		qe_data[i]->CreateNewQEGraph();
		qe_plot->Add(qe_data[i]->QEGraph);
	}
	
	FormatQEPlot();
	
	if (std::isnan(qe_plot_x_min)) {
		qe_plot_x_min = qe_plot->GetXaxis()->GetXmin();
	}
	if (std::isnan(pl_plot_x_max)) {
		qe_plot_x_max = qe_plot->GetXaxis()->GetXmax();
	}
	if (std::isnan(pl_plot_y_min)) {
		qe_plot_y_min = qe_plot->GetYaxis()->GetXmin();
	}
	if (std::isnan(pl_plot_y_max)) {
		qe_plot_y_max = qe_plot->GetYaxis()->GetXmax();
	}
	qe_plot->GetXaxis()->SetRangeUser(qe_plot_x_min, qe_plot_x_max);
	qe_plot->GetYaxis()->SetRangeUser(qe_plot_y_min, qe_plot_y_max);
	
	qe_plot_status = LYPLOT_NEEDS_REFRESH;
	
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
	gamma_plot->GetXaxis()->SetLabelOffset(gamma_plot_format.xAxisFormat.labelOffset);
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
	pl_plot->GetXaxis()->SetLabelOffset(pl_plot_format.xAxisFormat.labelOffset);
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

void LightYieldPlot::FormatQEPlot() {
	
	for (size_t i = 0; i < qe_data.size(); i++) {
		qe_data[i]->QEGraph->SetLineWidth(pl_plot_format.lineWidth);
		qe_data[i]->QEGraph->SetLineColor(pl_plot_format.lineColor);
	}
	
	qe_plot->Paint("AL");
	
	// Format the X Axis
	qe_plot->GetXaxis()->SetTitle(qe_plot_x_axis_title.c_str());
	qe_plot->GetXaxis()->SetDecimals(qe_plot_format.xAxisFormat.setDecimals);
	qe_plot->GetXaxis()->CenterTitle(qe_plot_format.xAxisFormat.centerTitle);
	qe_plot->GetXaxis()->SetLabelFont(qe_plot_format.xAxisFormat.labelFont);
	qe_plot->GetXaxis()->SetLabelSize(qe_plot_format.xAxisFormat.labelSize);
	qe_plot->GetXaxis()->SetLabelOffset(qe_plot_format.xAxisFormat.labelOffset);
	qe_plot->GetXaxis()->SetTitleFont(qe_plot_format.xAxisFormat.titleFont);
	qe_plot->GetXaxis()->SetTitleSize(qe_plot_format.xAxisFormat.titleSize);
	qe_plot->GetXaxis()->SetTitleOffset(qe_plot_format.xAxisFormat.titleOffset);
	qe_plot->GetXaxis()->SetNdivisions(qe_plot_format.xAxisFormat.primaryDiv + 100*qe_plot_format.xAxisFormat.secondaryDiv + 10000*qe_plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	qe_plot->GetYaxis()->SetTitle(qe_plot_y_axis_title.c_str());
	qe_plot->GetYaxis()->SetDecimals(qe_plot_format.yAxisFormat.setDecimals);
	qe_plot->GetYaxis()->CenterTitle(qe_plot_format.yAxisFormat.centerTitle);
	qe_plot->GetYaxis()->SetLabelFont(qe_plot_format.yAxisFormat.labelFont);
	qe_plot->GetYaxis()->SetLabelSize(qe_plot_format.yAxisFormat.labelSize);
	qe_plot->GetYaxis()->SetLabelOffset(qe_plot_format.yAxisFormat.labelOffset);
	qe_plot->GetYaxis()->SetTitleFont(qe_plot_format.yAxisFormat.titleFont);
	qe_plot->GetYaxis()->SetTitleSize(qe_plot_format.yAxisFormat.titleSize);
	qe_plot->GetYaxis()->SetTitleOffset(qe_plot_format.yAxisFormat.titleOffset);
	qe_plot->GetYaxis()->SetNdivisions(qe_plot_format.yAxisFormat.primaryDiv + 100*qe_plot_format.yAxisFormat.secondaryDiv + 10000*qe_plot_format.yAxisFormat.tertiaryDiv, kTRUE);
	
}

Int_t LightYieldPlot::ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path, size_t qe_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	standards.push_back(new LYStandard(name, gamma_data, pl_data, qe_data[qe_index]));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path, Double_t pl_xmin, Double_t pl_xmax, size_t qe_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path, pl_xmin, pl_xmax);
	if (pl_data == NULL) {
		return -1;
	}
	
	standards.push_back(new LYStandard(name, gamma_data, pl_data, qe_data[qe_index]));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, size_t qe_index, size_t std_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	samples.push_back(new LYSample(name, gamma_data, pl_data, qe_data[qe_index], standards[std_index]));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, Double_t pl_xmin, Double_t pl_xmax, size_t qe_index, size_t std_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(name, gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(name, pl_path, pl_xmin, pl_xmax);
	if (pl_data == NULL) {
		return -1;
	}
	
	samples.push_back(new LYSample(name, gamma_data, pl_data, qe_data[qe_index], standards[std_index]));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewQEData(const char *name, const char *path) {
	
	TNtupleD *data = ReadDataFromQEFile(name, path);
	if (data == NULL) {
		return -1;
	}
	
	qe_data.push_back(new LYQEData(name, data));
	
	return 0;
}

void LightYieldPlot::DrawGammaPlot() {
	
	if (gamma_plot == NULL || gamma_plot_status == LYPLOT_NEEDS_UPDATE) {
		CreateNewGammaPlot();
	}
	
	active_plot = LYPLOT_GAMMA;
	gamma_plot->Draw("AL");
	
	for (size_t i = 0; i < standards.size(); i++) {
		if (standards[i]->compton_edge != NULL) {
			standards[i]->compton_edge->Draw("LSAME");
		}
	}
	for (size_t i = 0; i < samples.size(); i++) {
		if (samples[i]->compton_edge != NULL) {
			samples[i]->compton_edge->Draw("LSAME");
		}
	}
	
	gamma_plot_status = LYPLOT_OK;
}

void LightYieldPlot::DrawPLPlot() {
	
	if (pl_plot == NULL || pl_plot_status == LYPLOT_NEEDS_UPDATE) {
		CreateNewPLPlot();
	}
	
	active_plot = LYPLOT_PL;
	pl_plot->Draw("AL");
	pl_plot_status = LYPLOT_OK;
}

void LightYieldPlot::DrawQEPlot() {
	
	if (qe_plot == NULL || qe_plot_status == LYPLOT_NEEDS_UPDATE) {
		CreateNewQEPlot();
	}
	
	active_plot = LYPLOT_QE;
	qe_plot->Draw("AL");
	qe_plot_status = LYPLOT_OK;
}

void LightYieldPlot::DrawActive() {

	if (active_plot == LYPLOT_GAMMA && gamma_plot_status != LYPLOT_OK) {
		DrawGammaPlot();
	} else if (active_plot == LYPLOT_PL && pl_plot_status != LYPLOT_OK) {
		DrawPLPlot();
	} else if (active_plot == LYPLOT_QE && qe_plot_status != LYPLOT_OK) {
		DrawQEPlot();
	}
}

Int_t LightYieldPlot::NormalizePLPlot() {
	
	pl_plot_y_axis_title = "Intensity (arb. units)";
	
	if (pl_plot == NULL || pl_plot_status == LYPLOT_NEEDS_UPDATE) {
		CreateNewPLPlot();
	}
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->NormalizePLGraph();
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->NormalizePLGraph();
	}
	
	pl_plot_y_min = NAN;
	pl_plot_y_max = NAN;
	
	pl_plot_status = LYPLOT_NEEDS_UPDATE;
	DrawActive();
	
	return 0;
}

Int_t LightYieldPlot::CalculatePLDetectionEfficiencies() {
	
	for (size_t i = 0; i < standards.size(); i++) {
		standards[i]->CalculatePLDetectionEfficiency();
		std::cout << "PL Detection Efficiency of " << standards[i]->name << " is: " << standards[i]->pl_detection_efficiency << std::endl;
	}
	for (size_t i = 0; i < samples.size(); i++) {
		samples[i]->CalculatePLDetectionEfficiency();
		std::cout << "PL Detection Efficiency of " << samples[i]->name << " is: " << samples[i]->pl_detection_efficiency << std::endl;
	}
	
	return 0;
}

Int_t LightYieldPlot::FindStandardComptonEdgePosition(size_t index, Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess) {
	
	Int_t result =  standards[index]->FindComptonEdgePosition(fit_start, fit_end, edge_pos_guess, edge_width_guess);
	
	if (result == 0) {
		if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
			gamma_plot_status = LYPLOT_NEEDS_REFRESH;
		}
		DrawActive();
	}
	
	return result;
}

Int_t LightYieldPlot::FindSampleComptonEdgePosition(size_t index, Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess) {
	
	Int_t result =  samples[index]->FindComptonEdgePosition(fit_start, fit_end, edge_pos_guess, edge_width_guess);
	
	if (result == 0) {
		if (gamma_plot_status != LYPLOT_NEEDS_UPDATE) {
			gamma_plot_status = LYPLOT_NEEDS_REFRESH;
		}
		DrawActive();
	}
	
	return result;
}

Int_t LightYieldPlot::CalculateSampleLightYields() {
	
	for (size_t i = 0; i < samples.size(); i++) {
		Double_t sample_ly = samples[i]->LightYield();
		if (std::isnan(sample_ly) == 0) {
			
			std::cout << "Light Yield of Sample \"" << samples[i]->name << "\" is: " << sample_ly << " Ph/MeV" << std::endl;
			
		} else {
			std::cerr << "Error while calculating light yield for sample: " << samples[i]->name << std::endl;
			return -1;
		}
	}
	
	return 0;
}

Double_t *LightYieldPlot::GetSampleLightYields(size_t *n) {
	
	Double_t *results = (Double_t *) malloc(sizeof(Double_t) * samples.size());
	
	for (size_t i = 0; i < samples.size(); i++) {
		
		Double_t sample_ly = samples[i]->LightYield();
		
		if(std::isnan(sample_ly) == 0) {
			results[i] = sample_ly;
		} else {
			return NULL;
		}
	}
	
	if (n != NULL) {
		*n = samples.size();
	}
	
	return results;
}

TGraph *LightYieldPlot::CreateTGraphForGamma(const char *name, const char *path, TNtupleD **data_p) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < 7; i++) {
		std::string line;
		getline(input, line);
	}
	
	TNtupleD *data = new TNtupleD(name, name, "channel:energy:counts");
	data->ReadStream(input, NULL, ',');
	
	std::cout << "Finished Reading File: " << path << std::endl;
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t channel, counts;
	data->SetBranchAddress("channel", &channel);
	data->SetBranchAddress("counts", &counts);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, channel, counts);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}