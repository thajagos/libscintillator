#ifndef lightyield_hpp
#define lightyield_hpp

#include <string>
#include <vector>

#include "TROOT.h"
#include "TGraph.h"
#include "TMultiGraph.h"
#include "TNtupleD.h"

#include "format.hpp"


class LYStandard {
	friend class LightYieldPlot;
	
public:
	LYStandard(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data);
	virtual ~LYStandard();
	
protected:
	std::string name;
	TNtupleD *gammaData;
	TGraph *gammaGraph;
	TNtupleD *PLData;
	TGraph *PLGraph;
	
	Double_t norm_coeff;
	Bool_t is_normalized;
	
private:
	Int_t CreateNewGammaGraph();
	Int_t CreateNewPLGraph();
	
	Int_t NormalizePLGraph();
	
};

class LYSample : public LYStandard {
	friend class LightYieldPlot;
	
public:
	LYSample(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYStandard *standard);
	virtual ~LYSample();
	
private:
	LYStandard *standard;
	
	
};



class LightYieldPlot {
	
public:
	LightYieldPlot(TPad *pad, FormatManager *fm = NULL);
	virtual ~LightYieldPlot();
	
private:
	TMultiGraph *gamma_plot;
	TMultiGraph *pl_plot;
	std::vector<LYStandard *> standards;
	std::vector<LYSample *> samples;
	
	std::string gamma_file_read_format;
	char gamma_file_delim;
	size_t gamma_file_skiplines;
	std::string pl_file_read_format;
	char pl_file_delim;
	size_t pl_file_skiplines;
	
	FormatManager *format_manager;
	TPad *pad;
	struct histFormat1D gamma_plot_format;
	struct histFormat1D pl_plot_format;
	
	std::string gamma_plot_x_axis_title;
	std::string gamma_plot_y_axis_title;
	std::string pl_plot_x_axis_title;
	std::string pl_plot_y_axis_title;
	
	enum active_plot { LYPLOT_NONE, LYPLOT_GAMMA, LYPLOT_PL } active_plot;
	Bool_t gamma_plot_needs_update;
	Bool_t pl_plot_needs_update;
	
	Double_t gamma_plot_x_min, gamma_plot_x_max, gamma_plot_y_min, gamma_plot_y_max;
	Double_t pl_plot_x_min, pl_plot_x_max, pl_plot_y_min, pl_plot_y_max;
	
public:
	Double_t GammaPlotXMin() { return gamma_plot_x_min; };
	void SetGammaPlotXMin(Double_t value);
	Double_t GammaPlotXMax() { return gamma_plot_x_max; };
	void SetGammaPlotXMax(Double_t value);
	
private:
	TNtupleD *ReadDataFromGammaFile(const char *name, const char *path);
	TNtupleD *ReadDataFromPLFile(const char *name, const char *path);
	
	Int_t CreateNewGammaPlot();
	Int_t CreateNewPLPlot();
	
	void FormatGammaPlot();
	void FormatPLPlot();
	
public:
	Int_t ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path);
	Int_t ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, size_t std_index);
	
	void DrawGammaPlot();
	void DrawPLPlot();
	void DrawActive();
	
	Int_t NormalizePLPlot();
	
	
	
	
};




#endif
