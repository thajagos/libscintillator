#ifndef spectra_hpp
#define spectra_hpp

#include "TROOT.h"

#include "TGraph.h"
#include "TMultiGraph.h"
#include "TNtupleD.h"

#include "format.hpp"

class SpectraPlot {
	
public:
	SpectraPlot();
	
	static TNtupleD *CreateTNtupleDForPLEmission(const char *name, const char *path);
	static TNtupleD *CreateTNtupleDForPLExcitation(const char *name, const char *path);
	static TNtupleD *CreateTNtupleDForUVAbsorbance(const char *name, const char *path);
	
	static TGraph *CreateTGraphForPLEmission(const char *name, const char *path, TNtupleD **data_p=NULL);
	static TGraph *CreateTGraphForPLExcitation(const char *name, const char *path, TNtupleD **data_p=NULL);
	static TGraph *CreateTGraphForUVAbsorbance(const char *name, const char *path, TNtupleD **data_p=NULL);
	
	static TGraph *CreateTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, TGraph *old_graph=NULL);
	static TGraph *CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t min, Double_t max, TGraph *old_graph=NULL);
	static TGraph *CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t xmin, Double_t xmax, Double_t ymin, Double_t ymax, TGraph *old_graph=NULL);
	
	static TGraph *CreateTGraphMultiplyData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t value, TGraph *old_graph=NULL);
	
	
	
	
	
};







#endif
