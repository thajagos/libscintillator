#include "lightyield.hpp"

#include <fstream>

#include <libgen.h>
#include <string.h>


LYStandard::LYStandard() :
	gammaData(NULL),
	gammaGraph(NULL),
	PLData(NULL),
	PLGraph(NULL) {
		
}

LYStandard::LYStandard(TNtupleD *gamma_data, TNtupleD *pl_data) :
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

LYSample::LYSample() :
	LYStandard(),
	standard(NULL) {
	
}

LYSample::LYSample(TNtupleD *gamma_data, TNtupleD *pl_data, LYStandard *standard) :
	LYStandard(gamma_data, pl_data),
	standard(standard) {
		
	}

LYSample::~LYSample() {
	
}


LightYieldPlot::LightYieldPlot() :
	plot(NULL),
	gamma_file_read_format("channel:energy:counts"),
	gamma_file_delim(','),
	gamma_file_skiplines(7),
	pl_file_read_format("wavelength:counts"),
	pl_file_delim('	'),
	pl_file_skiplines(4) {
	
	plot = new TMultiGraph();
	
}

LightYieldPlot::~LightYieldPlot() {
	delete plot;
	/*
	for (size_t i = 0; i < standards.size(); i++) {
		delete standards[i].GammaData;T
		delete standards[i].GammaGraph;
		delete standards[i].PLData;
		delete standards[i].PLGraph;
	}
	for (size_t i = 0; i < samples.size(); i++) {
		delete samples[i].GammaData;
		delete samples[i].GammaGraph;
		delete samples[i].PLData;
		delete samples[i].PLGraph;
	}
	*/
}

TNtupleD *LightYieldPlot::ReadDataFromGammaFile(const char *path) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < gamma_file_skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	char *filename = basename(strdup(path));
	TNtupleD *data = new TNtupleD(filename, filename, gamma_file_read_format.c_str());
	free(filename);
	data->ReadStream(input, NULL, gamma_file_delim);
	
	return data;
}

TNtupleD *LightYieldPlot::ReadDataFromPLFile(const char *path) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < pl_file_skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	char *filename = basename(strdup(path));
	TNtupleD *data = new TNtupleD(filename, filename, pl_file_read_format.c_str());
	free(filename);
	data->ReadStream(input, NULL, pl_file_delim);
	
	return data;
}

/*
struct LYData LightYieldPlot::ReadNewLYData(const char *gamma_path, const char *pl_path) {
	
	struct LYData newdata;
	newdata.GammaData = ReadDataFromGammaFile(gamma_path);
	newdata.PLData = ReadDataFromPLFile(pl_path);
	
	newdata.GammaGraph = NULL;
	newdata.PLGraph = NULL;
	
	return newdata;
}
*/

Int_t LightYieldPlot::ReadNewStandard(const char *gamma_path, const char *pl_path) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	standards.push_back(LYStandard(gamma_data, pl_data));
	
	return 0;
}

Int_t LightYieldPlot::ReadNewSample(const char *gamma_path, const char *pl_path, size_t std_index) {
	
	TNtupleD *gamma_data = ReadDataFromGammaFile(gamma_path);
	if (gamma_data == NULL) {
		return -1;
	}
	
	TNtupleD *pl_data = ReadDataFromPLFile(pl_path);
	if (pl_data == NULL) {
		return -1;
	}
	
	samples.push_back(LYSample(gamma_data, pl_data, &standards[std_index]));
	
	return 0;
}