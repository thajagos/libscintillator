#ifndef lifetime_hpp
#define lifetime_hpp

#include "TROOT.h"

#include "TF1.h"
#include "TH1D.h"
#include "TNtupleD.h"

#include "format.hpp"
#include "units.hpp"

struct LTRange {
	Int_t start;
	Int_t end;
	Double_t timebase;
	Int_t bin_num;
};

class LifetimePlot {
	
public:
	LifetimePlot();
	
	static void CalculateBinNum(struct LTRange *range);
	static struct LTRange CreateRange(Int_t start, Int_t end, Double_t timebase);
	
	static TNtupleD *CreateTNtupleDForLifetime(const char *name, const char *path);
	
	static TH1D *CreateTH1DForData(TNtupleD *data, const char *col_name, LTRange range, TIME_UNIT tunit, TH1D *old_hist=NULL);
	static TH1D *CreateNormalizedTH1DForData(TNtupleD *data, const char *col_name, LTRange range, TIME_UNIT tunit, Double_t maxvalue=1.0, TH1D *old_hist=NULL);
	
	static TH1D *CreateTH1DForLifetime(const char *name, const char *path, LTRange range, TIME_UNIT tunit, TNtupleD **data_p=NULL);
	static TH1D *CreateNormalizedTH1DForLifetime(const char *name, const char *path, LTRange range, TIME_UNIT tunit, Double_t maxvalue=1.0, TNtupleD **data_p=NULL);
	
	static TF1 *FitTH1DExponential(TH1D *hist, Double_t start, Double_t end, Double_t I0_guess, Double_t lifetime_guess, const char *name=NULL, TFitResultPtr *fit_result=NULL, const char *options="");
	
	static Double_t CalculateMeanSquaredError(TH1D *hist, TF1 *fit);
	
	
	
};



#endif
