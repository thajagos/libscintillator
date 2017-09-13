#ifndef spectra_hpp
#define spectra_hpp

#include "TROOT.h"

#include "TGraph.h"
#include "TMultiGraph.h"
#include "TNtupleD.h"

#include "format.hpp"

enum SP_Inst_Mode { SP_INST_ABS, SP_INST_TR, SP_INST_PL_EX, SP_INST_PL_EM, SP_INST_PL_INT };

struct SpectrumPoint {
	Double_t x, y;
};

class SpectraPlot {
	
public:
	SpectraPlot();
	
	static TNtupleD *CreateTNtupleDForPLEmission(const char *name, const char *path, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TNtupleD *CreateTNtupleDForPLExcitation(const char *name, const char *path, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TNtupleD *CreateTNtupleDForUVAbsorbance(const char *name, const char *path, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TNtupleD *CreateTNtupleDForUVTransmission(const char *name, const char *path, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TNtupleD *CreateTNtupleDForUSB2000(const char *name, const char *path, Double_t xmin=-INFINITY, Double_t xmax=INFINITY, enum SP_Inst_Mode mode=SP_INST_PL_INT);
	static TNtupleD *CreateTNtupleDForCSV_XY(const char *name, const char *path, size_t skiplines=0, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	
	static TGraph *CreateTGraphForPLEmission(const char *name, const char *path, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TGraph *CreateTGraphForPLExcitation(const char *name, const char *path, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TGraph *CreateTGraphForUVAbsorbance(const char *name, const char *path, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TGraph *CreateTGraphForUVTransmission(const char *name, const char *path, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static TGraph *CreateTGraphForUSB2000(const char *name, const char *path, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY, enum SP_Inst_Mode mode=SP_INST_PL_INT);
	static TGraph *CreateTGraphForCSV_XY(const char *name, const char *path, size_t skiplines=0, TNtupleD **data_p=NULL, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	
	static TGraph *CreateTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, TGraph *old_graph=NULL);
	static TGraph *CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t ymin, Double_t ymax, TGraph *old_graph=NULL);
	static TGraph *CreateScaledTGraphForData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t xmin, Double_t xmax, Double_t ymin, Double_t ymax, TGraph *old_graph=NULL);
	
	static TGraph *CreateTGraphMultiplyData(TNtupleD *data, const char *x_col_name, const char *y_col_name, Double_t value, TGraph *old_graph=NULL);
	
	static struct SpectrumPoint GetPoint(TGraph *graph, Double_t x);
	
	static struct SpectrumPoint FindMin(TGraph *graph, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	static struct SpectrumPoint FindMax(TGraph *graph, Double_t xmin=-INFINITY, Double_t xmax=INFINITY);
	
	static Double_t Integrate(TGraph *graph);
	static Double_t Integrate(TGraph *graph, Double_t xstart, Double_t xend, Double_t dx);
	
	
	static TGraph *TGraphMovingAverage(TGraph *graph, UInt_t wsize, bool replace=false);
	static TGraph *TGraphScale(TGraph *graph, Double_t xmin, Double_t xmax, Double_t ymin, Double_t ymax, bool replace=false);
	static TGraph *TGraphScale(TGraph *graph, Double_t ymin, Double_t ymax, bool replace=false);
	static TGraph *TGraphScaleManual(TGraph *graph, Double_t old_min, Double_t old_max, Double_t new_min, Double_t new_max, bool replace=false);
	
	static TGraph *BaselineSubtractAverage(TGraph *graph, Double_t bl_start, Double_t bl_end, Double_t bl_dx, bool replace=false);
	
	static TGraph *TGraphAdd(TGraph *graph, Double_t value, bool replace=false);			// graph + value
	static TGraph *TGraphSubtract(TGraph *graph, Double_t value, bool replace=false);		// graph - value
	static TGraph *TGraphMultiply(TGraph *graph, Double_t value, bool replace=false);		// graph * value
	static TGraph *TGraphDivide(TGraph *graph, Double_t value, bool replace=false);			// graph / value
	
	static TGraph *TGraphAdd(TGraph *graph1, TGraph *graph2, bool replace=false);			// graph1 + graph2
	static TGraph *TGraphSubtract(TGraph *graph1, TGraph *graph2, bool replace=false);		// graph1 - graph2
	static TGraph *TGraphMultiply(TGraph *graph1, TGraph *graph2, bool replace=false);		// graph1 * graph2
	static TGraph *TGraphDivide(TGraph *graph1, TGraph *graph2, bool replace=false);		// graph1 / graph2
	
	static TGraph *TGraphSubrange(TGraph *graph, Double_t xmin, Double_t xmax, bool replace=false);
	
	
};







#endif
