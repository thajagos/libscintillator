#include "spectra.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "files.hpp"


SpectraPlot::SpectraPlot() {
	
}

TNtupleD *SpectraPlot::CreateTNtupleDForPLEmission(const char *name, const char *path) {
	return FILES::CreateTNtupleDFromFile(name, path, 4, "wavelength:counts", '	');
}

TNtupleD *SpectraPlot::CreateTNtupleDForPLExcitation(const char *name, const char *path) {
	return FILES::CreateTNtupleDFromFile(name, path, 4, "uncorr_wav:uncorr:ref_wav:ref:corr_wav:corr", '	');
}

TNtupleD *SpectraPlot::CreateTNtupleDForUVAbsorbance(const char *name, const char *path) {
	return FILES::CreateTNtupleDFromFile(name, path, 2, "wavelength:absorbance", ',');
}

TNtupleD *SpectraPlot::CreateTNtupleDForUSB2000(const char *name, const char *path, Double_t xmin, Double_t xmax, enum SP_Inst_Mode mode) {
	return FILES::CreateTNtupleDFromFile(name, path, 1, "wavelength:intensity", ',', "wavelength", xmin, xmax);
}

TGraph *SpectraPlot::CreateTGraphForPLEmission(const char *name, const char *path, TNtupleD **data_p) {
	
	TNtupleD *data = CreateTNtupleDForPLEmission(name, path);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t wavelength, counts;
	data->SetBranchAddress("wavelength", &wavelength);
	data->SetBranchAddress("counts", &counts);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, wavelength, counts);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphForPLExcitation(const char *name, const char *path, TNtupleD **data_p) {
	
	TNtupleD *data = CreateTNtupleDForPLExcitation(name, path);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t wavelength, counts;
	data->SetBranchAddress("corr_wav", &wavelength);
	data->SetBranchAddress("corr", &counts);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, wavelength, counts);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphForUVAbsorbance(const char *name, const char *path, TNtupleD **data_p) {
	
	TNtupleD *data = CreateTNtupleDForUVAbsorbance(name, path);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t wavelength, absorbance;
	data->SetBranchAddress("wavelength", &wavelength);
	data->SetBranchAddress("absorbance", &absorbance);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, wavelength, absorbance);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphForUSB2000(const char *name, const char *path, TNtupleD **data_p, Double_t xmin, Double_t xmax, enum SP_Inst_Mode mode) {
	
	TNtupleD *data = CreateTNtupleDForUSB2000(name, path, xmin, xmax, mode);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t wavelength, intensity;
	data->SetBranchAddress("wavelength", &wavelength);
	data->SetBranchAddress("intensity", &intensity);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, wavelength, intensity);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, TGraph *old_graph) {
	
	Long64_t datasize = data->GetEntries();
	
	std::string name;
	
	if (old_graph == NULL) {
		name = std::string(data->GetName());
		name.append("_graph");
	} else {
		name = std::string(old_graph->GetName());
		delete old_graph;
	}
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t x_value, y_value;
	data->SetBranchAddress(x_col_name, &x_value);
	data->SetBranchAddress(y_col_name, &y_value);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, x_value, y_value);
	}
	data->ResetBranchAddresses();
	
	return graph;
}

TGraph *SpectraPlot::CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t min, Double_t max, TGraph *old_graph) {
	
	Double_t data_min = data->GetMinimum(y_col_name);
	Double_t data_max = data->GetMaximum(y_col_name);
	
	Long64_t datasize = data->GetEntries();
	
	std::string name;
	
	if (old_graph == NULL) {
		name = std::string(data->GetName());
		name.append("_scaled");
	} else {
		name = std::string(old_graph->GetName());
		delete old_graph;
	}
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t x_value, y_value;
	data->SetBranchAddress(x_col_name, &x_value);
	data->SetBranchAddress(y_col_name, &y_value);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		
		y_value = (y_value - data_min) / (data_max - data_min) * (max - min) + min;
		
		graph->SetPoint(i, x_value, y_value);
	}
	data->ResetBranchAddresses();
	
	return graph;
}

TGraph *SpectraPlot::CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t xmin, Double_t xmax, Double_t ymin, Double_t ymax, TGraph *old_graph) {
	
	std::stringstream min_exp;
	min_exp << x_col_name << "<" << xmin;
	
	std::stringstream max_exp;
	max_exp << x_col_name << "<" << xmax;
	
	Long64_t index_min = data->GetEntries(min_exp.str().c_str());
	Long64_t index_max = data->GetEntries(max_exp.str().c_str());
	
	// Step through data to find the min and max within the specified range
	Double_t x_value, y_value, data_min, data_max;
	data->SetBranchAddress(x_col_name, &x_value);
	data->SetBranchAddress(y_col_name, &y_value);
	
	data->GetEntry(index_min);
	data_min = data_max = y_value;
	
	for (int i = index_min + 1; i <= index_max; i++) {
		data->GetEntry(i);
		if (y_value < data_min) {
			data_min = y_value;
		} else if (y_value > data_max) {
			data_max = y_value;
		}
	}
	
	// Step through data again to fill a new graph with the scaled values
	Long64_t datasize = data->GetEntries();
	
	std::string name;
	
	if (old_graph == NULL) {
		name = std::string(data->GetName());
		name.append("_scaled");
	} else {
		name = std::string(old_graph->GetName());
		delete old_graph;
	}
	
	TGraph *graph = new TGraph(datasize);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		
		y_value = (y_value - data_min) / (data_max - data_min) * (ymax - ymin) + ymin;
		
		graph->SetPoint(i, x_value, y_value);
	}
	data->ResetBranchAddresses();
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphMultiplyData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t value, TGraph *old_graph) {
	
	Long64_t datasize = data->GetEntries();
	
	std::string name;
	
	if (old_graph == NULL) {
		name = std::string(data->GetName());
	} else {
		name = std::string(old_graph->GetName());
		delete old_graph;
	}
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t x_value, y_value;
	data->SetBranchAddress(x_col_name, &x_value);
	data->SetBranchAddress(y_col_name, &y_value);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, x_value, y_value * value);
	}
	data->ResetBranchAddresses();
	
	return graph;
	
}
