#include "files.hpp"

#include <fstream>
#include <iostream>

TNtupleD *FILES::CreateTNtupleDFromFile(const char *name, const char *path, size_t skiplines, const char *varlist, char delimeter) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return NULL;
	}
	
	for (size_t i = 0; i < skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	TNtupleD *data = new TNtupleD(name, name, varlist);
	data->ReadStream(input, NULL, delimeter);
	
	return data;
}