#include "spectra.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "files.hpp"


SpectraPlot::SpectraPlot() {
	
}

TNtupleD *SpectraPlot::CreateTNtupleDForPLEmission(const char *name, const char *path, Double_t xmin, Double_t xmax) {
	return FILES::CreateTNtupleDFromFile(name, path, 4, "wavelength:counts", '	', "wavelength", xmin, xmax);
}

TNtupleD *SpectraPlot::CreateTNtupleDForPLExcitation(const char *name, const char *path, Double_t xmin, Double_t xmax) {
	return FILES::CreateTNtupleDFromFile(name, path, 4, "uncorr_wav:uncorr:ref_wav:ref:corr_wav:corr", '	', "corr_wav", xmin, xmax);
}

TNtupleD *SpectraPlot::CreateTNtupleDForUVAbsorbance(const char *name, const char *path, Double_t xmin, Double_t xmax) {
	return FILES::CreateTNtupleDFromFile(name, path, 2, "wavelength:absorbance", ',', "wavelength", xmin, xmax);
}

TNtupleD *SpectraPlot::CreateTNtupleDForUVTransmission(const char *name, const char *path, Double_t xmin, Double_t xmax) {
	return FILES::CreateTNtupleDFromFile(name, path, 2, "wavelength:transmission", ',', "wavelength", xmin, xmax);
}

TNtupleD *SpectraPlot::CreateTNtupleDForUSB2000(const char *name, const char *path, Double_t xmin, Double_t xmax, enum SP_Inst_Mode mode) {
	return FILES::CreateTNtupleDFromFile(name, path, 1, "wavelength:intensity", ',', "wavelength", xmin, xmax);
}

TNtupleD *SpectraPlot::CreateTNtupleDForCSV_XY(const char *name, const char *path, size_t skiplines, Double_t xmin, Double_t xmax) {
	return FILES::CreateTNtupleDFromFile(name, path, skiplines, "X:Y", ',', "X", xmin, xmax);
}

TGraph *SpectraPlot::CreateTGraphForPLEmission(const char *name, const char *path, TNtupleD **data_p, Double_t xmin, Double_t xmax) {
	
	TNtupleD *data = CreateTNtupleDForPLEmission(name, path, xmin, xmax);
	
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

TGraph *SpectraPlot::CreateTGraphForPLExcitation(const char *name, const char *path, TNtupleD **data_p, Double_t xmin, Double_t xmax) {
	
	TNtupleD *data = CreateTNtupleDForPLExcitation(name, path, xmin, xmax);
	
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

TGraph *SpectraPlot::CreateTGraphForUVAbsorbance(const char *name, const char *path, TNtupleD **data_p, Double_t xmin, Double_t xmax) {
	
	TNtupleD *data = CreateTNtupleDForUVAbsorbance(name, path, xmin, xmax);
	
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

TGraph *SpectraPlot::CreateTGraphForUVTransmission(const char *name, const char *path, TNtupleD **data_p, Double_t xmin, Double_t xmax) {
	
	TNtupleD *data = CreateTNtupleDForUVTransmission(name, path, xmin, xmax);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step through data and find each set of values to fill into the graph
	Double_t wavelength, transmission;
	data->SetBranchAddress("wavelength", &wavelength);
	data->SetBranchAddress("transmission", &transmission);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, wavelength, transmission);
	}
	data->ResetBranchAddresses();
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return graph;
}

TGraph *SpectraPlot::CreateTGraphForCSV_XY(const char *name, const char *path, size_t skiplines, TNtupleD **data_p, Double_t xmin, Double_t xmax) {
	
	TNtupleD *data = CreateTNtupleDForCSV_XY(name, path, skiplines, xmin, xmax);
	
	Long64_t datasize = data->GetEntries();
	
	TGraph *graph = new TGraph(datasize);
	
	// Step trhough data and find each set of values to fill into the graph
	Double_t curr_x, curr_y;
	data->SetBranchAddress("X", &curr_x);
	data->SetBranchAddress("Y", &curr_y);
	
	for (int i = 0; i < datasize; i++) {
		data->GetEntry(i);
		graph->SetPoint(i, curr_x, curr_y);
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

TGraph *SpectraPlot::CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t ymin, Double_t ymax, TGraph *old_graph) {
	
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
		
		y_value = (y_value - data_min) / (data_max - data_min) * (ymax - ymin) + ymin;
		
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

struct SpectrumPoint SpectraPlot::GetPoint(TGraph *graph, Double_t x) {
	
	struct SpectrumPoint point;
	
	point.x = x;
	point.y = graph->Eval(x);
	
	std::cout << "Value of point is (" << point.x << ", " << point.y << ")" << std::endl;
	
	return point;
}

struct SpectrumPoint SpectraPlot::FindMin(TGraph *graph, Double_t xmin, Double_t xmax) {
	
	struct SpectrumPoint min = {0, INFINITY};
	
	Int_t npoints = graph->GetN();
	
	Double_t x_test, y_test;
	
	for (int i = 0; i < npoints; i++) {
		graph->GetPoint(i, x_test, y_test);
		if (x_test >= xmin && x_test <= xmax && y_test < min.y) {
			min.x = x_test;
			min.y = y_test;
		}
	}
	
	std::cout << "Value of min is (" << min.x << ", " << min.y << ")" << std::endl;
	
	return min;
}

struct SpectrumPoint SpectraPlot::FindMax(TGraph *graph, Double_t xmin, Double_t xmax) {
	
	struct SpectrumPoint max = {0, -INFINITY};
	
	Int_t npoints = graph->GetN();
	
	Double_t x_test, y_test;
	
	for (int i = 0; i < npoints; i++) {
		graph->GetPoint(i, x_test, y_test);
		if (x_test >= xmin && x_test <= xmax && y_test > max.y) {
			max.x = x_test;
			max.y = y_test;
		}
	}
	
	std::cout << "Value of max is (" << max.x << ", " << max.y << ")" << std::endl;
	
	return max;
}

Double_t SpectraPlot::Integrate(TGraph *graph) {
	
	Int_t npoints = graph->GetN();
	if (npoints < 2) {
		return NAN;
	}
	
	Double_t prev_x, prev_y;
	graph->GetPoint(0, prev_x, prev_y);
	Double_t curr_x, curr_y;
	Double_t sum = 0;
	
	for (int i = 1; i < npoints; i++) {
		
		graph->GetPoint(i, curr_x, curr_y);
		
		sum += (curr_x - prev_x) * ((prev_y + curr_y) / 2);
		
		prev_x = curr_x;
		prev_y = curr_y;
		
	}
	
	std::cout << "Value of Integral is: " << sum << std::endl;
	
	return sum;
}

Double_t SpectraPlot::Integrate(TGraph *graph, Double_t xstart, Double_t xend, Double_t dx) {
	
	Double_t prev_x = xstart;
	Double_t prev_y = graph->Eval(xstart);
	Double_t curr_x, curr_y;
	Double_t sum = 0;
	
	while (prev_x < xend) {
		
		curr_x = prev_x + dx;
		if (curr_x > xend) {
			curr_x = xend;
		}
		curr_y = graph->Eval(curr_x);
		
		sum += (curr_x - prev_x) * ((prev_y + curr_y) / 2);
		
		prev_x = curr_x;
		prev_y = curr_y;
		
	}
	
	std::cout << "Value of Integral is: " << sum << std::endl;
	
	return sum;
}


TGraph *SpectraPlot::TGraphMovingAverage(TGraph *graph, UInt_t wsize, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *current, *averaged;
	
	// Allocate temporary TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		averaged = graph;
	} else {
		current = graph;
		averaged = new TGraph(*graph);
		
		// Rename the new TGraph
		std::string name = std::string(graph->GetName());
		name.append("_mwaveraged");
		averaged->SetName(name.c_str());
		
	}
	
	// Step through the graph data
	Double_t curr_x, curr_y;
	
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		Double_t win_x, win_y;
		Double_t sum = 0;
		
		for (int j = i - (int) wsize; j <= i + (int) wsize; j++) {
			
			if (j < 0) {					// Case where j is below the lower bound of the graph's data
				current->GetPoint(0, win_x, win_y);
			} else if (j >= graphsize) {	// Case where j is greater than the upper bound
				current->GetPoint(graphsize - 1, win_x, win_y);
			} else {
				current->GetPoint(j, win_x, win_y);
			}
			
			sum+=win_y;
		}
		
		Double_t average_y = sum / (2 * wsize + 1);
		
		averaged->SetPoint(i, curr_x, average_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return averaged;
}

TGraph *SpectraPlot::TGraphScale(TGraph *graph, Double_t xmin, Double_t xmax, Double_t ymin, Double_t ymax, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	SpectrumPoint graph_min = FindMin(graph, xmin, xmax);
	SpectrumPoint graph_max = FindMax(graph, xmin, xmax);
	
	TGraph *current, *scaled;
	
	// Allocate temporary TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		scaled = graph;
	} else {
		current = graph;
		scaled = new TGraph(*graph);
		
		// Rename the new TGraph
		std::string name = std::string(graph->GetName());
		name.append("_scaled");
		scaled->SetName(name.c_str());
	}
	
	// Step through the current graph and update the scaled graph from the calculated values
	Double_t curr_x, curr_y, scaled_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		scaled_y = (curr_y - graph_min.y) / (graph_max.y - graph_min.y) * (ymax - ymin) + ymin;
		
		scaled->SetPoint(i, curr_x, scaled_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return scaled;
}

TGraph *SpectraPlot::TGraphScale(TGraph *graph, Double_t ymin, Double_t ymax, bool replace) {
	return SpectraPlot::TGraphScale(graph, -INFINITY, INFINITY, ymin, ymax, replace);
}

TGraph *SpectraPlot::TGraphScaleManual(TGraph *graph, Double_t old_min, Double_t old_max, Double_t new_min, Double_t new_max, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *scaled;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		scaled = graph;
	} else {
		scaled = new TGraph(*graph);
		
		// Rename the new TGraph
		std::string name = std::string(graph->GetName());
		name.append("_scaled");
		scaled->SetName(name.c_str());
	}
	
	// Step through the scaled graph and recalculate the point values
	Double_t curr_x, curr_y, scaled_y;
	for (int i = 0; i < graphsize; i++) {
		graph->GetPoint(i, curr_x, curr_y);
		
		scaled_y = (curr_y - old_min) / (old_max - old_min) * (new_max - new_min) + new_min;
		
		scaled->SetPoint(i, curr_x, scaled_y);
	}
	
	return scaled;
}


TGraph *SpectraPlot::BaselineSubtractAverage(TGraph *graph, Double_t bl_start, Double_t bl_end, Double_t bl_dx, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	// Calculate the average value over the baseline region
	Double_t average = SpectraPlot::Integrate(graph, bl_start, bl_end, bl_dx) / (bl_end - bl_start);
	
	TGraph *current, *subtracted;
	
	// Allocate temporary TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		subtracted = graph;
	} else {
		current = graph;
		subtracted = new TGraph(*graph);
		
		// Rename the new TGraph
		std::string name = std::string(graph->GetName());
		name.append("_blsubtracted");
		subtracted->SetName(name.c_str());
	}
	
	
	// Step through the graph data and subtract the baseline average from the y-values
	Double_t curr_x, curr_y, subtracted_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		subtracted_y = curr_y - average;
		
		subtracted->SetPoint(i, curr_x, subtracted_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return subtracted;
}


TGraph *SpectraPlot::TGraphAdd(TGraph *graph, Double_t value, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *current, *added;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		added = graph;
	} else {
		current = graph;
		added = new TGraph(*graph);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph->GetName() << "_+_" << value;
		added->SetName(name.str().c_str());
	}
	
	// Step through the graph data and add value to each point
	Double_t curr_x, curr_y, added_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		added_y = curr_y + value;
		
		added->SetPoint(i, curr_x, added_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return added;
}

TGraph *SpectraPlot::TGraphSubtract(TGraph *graph, Double_t value, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *current, *subtracted;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		subtracted = graph;
	} else {
		current = graph;
		subtracted = new TGraph(*graph);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph->GetName() << "_+_" << value;
		subtracted->SetName(name.str().c_str());
	}
	
	// Step through the graph data and subtract value from each point
	Double_t curr_x, curr_y, subtracted_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		subtracted_y = curr_y - value;
		
		subtracted->SetPoint(i, curr_x, subtracted_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return subtracted;
}

TGraph *SpectraPlot::TGraphMultiply(TGraph *graph, Double_t value, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *current, *multiplied;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		multiplied = graph;
	} else {
		current = graph;
		multiplied = new TGraph(*graph);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph->GetName() << "_+_" << value;
		multiplied->SetName(name.str().c_str());
	}
	
	// Step through the graph data and multiply each point by value
	Double_t curr_x, curr_y, multiplied_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		multiplied_y = curr_y * value;
		
		multiplied->SetPoint(i, curr_x, multiplied_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return multiplied;
}

TGraph *SpectraPlot::TGraphDivide(TGraph *graph, Double_t value, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	TGraph *current, *divided;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph);
		divided = graph;
	} else {
		current = graph;
		divided = new TGraph(*graph);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph->GetName() << "_+_" << value;
		divided->SetName(name.str().c_str());
	}
	
	// Step through the graph data and divide each point by value
	Double_t curr_x, curr_y, divided_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		divided_y = curr_y / value;
		
		divided->SetPoint(i, curr_x, divided_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return divided;
}

TGraph *SpectraPlot::TGraphAdd(TGraph *graph1, TGraph *graph2, bool replace) {
	
	Int_t graphsize = graph1->GetN();
	
	TGraph *current, *added;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph1);
		added = graph1;
	} else {
		current = graph1;
		added = new TGraph(*graph1);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph1->GetName() << "_+_" << graph2->GetName();
		added->SetName(name.str().c_str());
	}
	
	// Step through the graph1 data and add interpolated values from graph2
	Double_t curr_x, curr_y, added_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		added_y = curr_y + graph2->Eval(curr_x);
		
		added->SetPoint(i, curr_x, added_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return added;
}

TGraph *SpectraPlot::TGraphSubtract(TGraph *graph1, TGraph *graph2, bool replace) {
	
	Int_t graphsize = graph1->GetN();
	
	TGraph *current, *subtracted;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph1);
		subtracted = graph1;
	} else {
		current = graph1;
		subtracted = new TGraph(*graph1);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph1->GetName() << "_-_" << graph2->GetName();
		subtracted->SetName(name.str().c_str());
	}
	
	// Step through the graph1 data and subtract interpolated values from graph2
	Double_t curr_x, curr_y, subtracted_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		subtracted_y = curr_y - graph2->Eval(curr_x);
		
		subtracted->SetPoint(i, curr_x, subtracted_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return subtracted;
}

TGraph *SpectraPlot::TGraphMultiply(TGraph *graph1, TGraph *graph2, bool replace) {
	
	Int_t graphsize = graph1->GetN();
	
	TGraph *current, *multiplied;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph1);
		multiplied = graph1;
	} else {
		current = graph1;
		multiplied = new TGraph(*graph1);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph1->GetName() << "_*_" << graph2->GetName();
		multiplied->SetName(name.str().c_str());
	}
	
	// Step through the graph1 data and multiply interpolated values from graph2
	Double_t curr_x, curr_y, multiplied_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		multiplied_y = curr_y * graph2->Eval(curr_x);
		
		multiplied->SetPoint(i, curr_x, multiplied_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return multiplied;
}

TGraph *SpectraPlot::TGraphDivide(TGraph *graph1, TGraph *graph2, bool replace) {
	
	Int_t graphsize = graph1->GetN();
	
	TGraph *current, *divided;
	
	// Allocate new TGraph depending on the value of replace
	if (replace) {
		current = new TGraph(*graph1);
		divided = graph1;
	} else {
		current = graph1;
		divided = new TGraph(*graph1);
		
		// Rename the new TGraph
		std::stringstream name;
		name << graph1->GetName() << "_/_" << graph2->GetName();
		divided->SetName(name.str().c_str());
	}
	
	// Step through the graph1 data and divide interpolated values from graph2
	Double_t curr_x, curr_y, divided_y;
	for (int i = 0; i < graphsize; i++) {
		current->GetPoint(i, curr_x, curr_y);
		
		divided_y = curr_y / graph2->Eval(curr_x);
		
		divided->SetPoint(i, curr_x, divided_y);
	}
	
	// Cleanup
	if (replace) {
		delete current;
	}
	
	return divided;
}


TGraph *SpectraPlot::TGraphSubrange(TGraph *graph, Double_t xmin, Double_t xmax, bool replace) {
	
	Int_t graphsize = graph->GetN();
	
	// Allocate a new TGraph to hold the subrange
	TGraph *subrange = new TGraph();
	
	// Rename the new TGraph
	std::stringstream name;
	name << graph->GetName() << "_" << xmin << "-" << xmax;
	
	// Step through the graph data and select only points w/ x-values that are inclusively between xmin and xmax
	Double_t curr_x, curr_y;
	for (int i = 0; i < graphsize; i++) {
		graph->GetPoint(i, curr_x, curr_y);
		
		if (curr_x >= xmin && curr_x <= xmax) {
			subrange->SetPoint(subrange->GetN(), curr_x, curr_y);
		}
	}
	
	if (replace) {
		
		*graph = *subrange;
		
		// Cleanup
		delete subrange;
		
		return graph;
		
	} else {
		return subrange;
	}
}