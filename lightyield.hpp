#ifndef lightyield_hpp
#define lightyield_hpp

#include "TROOT.h"

#include "TMultiGraph.h"

#include "format.hpp"

class LightYieldPlot {
	
public:
	LightYieldPlot();
	virtual ~LightYieldPlot();
	
	TMultiGraph *plot;
	
	
	
};




#endif
