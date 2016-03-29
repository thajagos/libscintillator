#ifndef utilities_hpp
#define utilities_hpp

#include "TROOT.h"
#include "TH1D.h"

#include <fstream>
#include <iostream>

namespace ScintUtils {
	
	Int_t PrintTH1D(TH1D *hist, std::ostream& stream=std::cout);
	Int_t PrintTH1D(TH1D *hist, const char *filename);
	
	
	
	
	
}





#endif