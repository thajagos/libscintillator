#include "lightyield.hpp"


LightYieldPlot::LightYieldPlot() :
	plot(NULL) {
	
	plot = new TMultiGraph();
	
}

LightYieldPlot::~LightYieldPlot() {
	delete plot;
}