#ifndef statistics_hpp
#define statistics_hpp

#include "TROOT.h"

#include "TF1.h"
#include "TH1D.h"

namespace Statistics {
	
	Double_t MeanSquaredError(TH1D *hist, TF1 *fit);
	
	Double_t MeanAbsolutePercentageError(TH1D *hist, TF1 *fit);
	Double_t SymmetricMeanAbsolutePercentageError(TH1D *hist, TF1 *fit);
	
	
	
}



#endif