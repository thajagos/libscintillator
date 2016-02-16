#ifndef files_hpp
#define files_hpp

#include "TROOT.h"

#include "TNtupleD.h"

namespace FILES {
	
	TNtupleD *CreateTNtupleDFromFile(const char *name, const char *path, size_t skiplines, const char *varlist, char delimeter='	', const char *range_select_name=NULL, Double_t range_min=-INFINITY, Double_t range_max=INFINITY);
	
	
}




#endif