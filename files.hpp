#ifndef files_hpp
#define files_hpp

#include "TROOT.h"

#include "TNtupleD.h"

namespace FILES {
	
	TNtupleD *CreateTNtupleDFromFile(const char *name, const char *path, size_t skiplines, const char *varlist, char delimeter='	');
	
	
	
}




#endif