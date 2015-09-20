#include "psdplot.hpp"

#include <fstream>


PSD_plot::PSD_plot(const char *path, const char *name, size_t skiplines) :
	name(name),
	data(NULL),
	energy_calib(NULL),
	plot(NULL),
	file_read_format("i:j:height:total:slow:cc"),
	delim(',') {
	
	ReadDataFromFile(path, skiplines);
	
}

PSD_plot::~PSD_plot() {
	
}

Int_t PSD_plot::ReadDataFromFile(const char *path, size_t skiplines) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return -1;
	}
	
	for (size_t i = 0; i < skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	delete data;
	data = new TNtupleD(name.c_str(), name.c_str(), file_read_format.c_str());
	data->ReadStream(input, NULL, delim);

	return 0;
}

Int_t PSD_plot::CreateNewEnergyCalib() {
	
	return 0;
}

Int_t PSD_plot::CreateNewPlot() {
	
	return 0;
}