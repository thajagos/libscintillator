#include "files.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

#include <math.h>

TNtupleD *FILES::CreateTNtupleDFromFile(const char *name, const char *path, size_t skiplines, const char *varlist, char delimeter, const char *range_select_name, Double_t range_min, Double_t range_max) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	std::string dataname = std::string(name);
	if (range_select_name != NULL) {
		dataname.append("_raw");
	}
	
	TNtupleD *data = new TNtupleD(dataname.c_str(), dataname.c_str(), varlist);
	data->ReadStream(input, NULL, delimeter);
	
	if (range_select_name != NULL && (std::isfinite(range_min) || std::isfinite(range_max))) {
		
		std::ostringstream selection;
		
		if (std::isfinite(range_min)) {
			selection << range_select_name << " >= " << range_min << " && ";
		}
		if (std::isfinite(range_max)) {
			selection << range_select_name << " <= " << range_max;
		}
		
		TNtupleD *range = (TNtupleD *) data->CopyTree(selection.str().c_str());
		
		delete data;
		
		data = range;
	}
	
	return data;
}