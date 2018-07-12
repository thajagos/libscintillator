#ifndef lightyield_hpp
#define lightyield_hpp

#include <string>
#include <vector>

#include "TROOT.h"
#include "TGraph.h"
#include "TMultiGraph.h"
#include "TNtupleD.h"

#include "Math/Interpolator.h"

#include "format.hpp"

class LYQEData;

class LYStandard {
	friend class LightYieldPlot;
	friend class LYSample;
	
public:
	LYStandard(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYQEData *qe_data);
	virtual ~LYStandard();
	
protected:
	std::string name;
	TNtupleD *gammaData;
	TGraph *gammaGraph;
	TNtupleD *PLData;
	TGraph *PLGraph;
	LYQEData *QEData;
	TNtupleD *QEDataInterpolated;
	TF1 *compton_edge;
	
	Double_t norm_coeff;
	Bool_t is_normalized;
	Double_t pl_detection_efficiency;
	Double_t compton_edge_position;
	Double_t light_yield;
	
public:
	virtual Double_t LightYield() { return light_yield; };
	void SetLightYield(Double_t value) { light_yield = value; };
	
private:
	Int_t CreateNewGammaGraph();
	Int_t CreateNewPLGraph();
	
	Int_t NormalizePLGraph();
	Int_t CalculatePLDetectionEfficiency();
	Int_t FindComptonEdgePosition(Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess);
};

class LYSample : public LYStandard {
	friend class LightYieldPlot;
	
public:
	LYSample(const char *name, TNtupleD *gamma_data, TNtupleD *pl_data, LYQEData *qe_data, LYStandard *standard);
	virtual ~LYSample();
	
private:
	LYStandard *standard;
	
public:
	virtual Double_t LightYield();
	
	
};


class LYQEData {
	friend class LightYieldPlot;
	
public:
	LYQEData(const char *name, TNtupleD *qe_data);
	virtual ~LYQEData();
	
private:
	std::string name;
	TNtupleD *QEData;
	TGraph *QEGraph;
	
	Int_t CreateNewQEGraph();

public:
	TNtupleD *InterpolateQEData(TNtupleD *PLData);
	
};


class LightYieldPlot {
	
public:
	LightYieldPlot(TPad *pad, FormatManager *fm = NULL);
	virtual ~LightYieldPlot();
	
private:
	TMultiGraph *gamma_plot;
	TMultiGraph *pl_plot;
	TMultiGraph *qe_plot;
	std::vector<LYStandard *> standards;
	std::vector<LYSample *> samples;
	std::vector<LYQEData *> qe_data;
	
	std::string gamma_file_read_format;
	char gamma_file_delim;
	size_t gamma_file_skiplines;
	std::string pl_file_read_format;
	char pl_file_delim;
	size_t pl_file_skiplines;
	std::string qe_file_read_format;
	char qe_file_delim;
	size_t qe_file_skiplines;
	
	FormatManager *format_manager;
	TPad *pad;
	struct histFormat1D gamma_plot_format;
	struct histFormat1D pl_plot_format;
	struct histFormat1D qe_plot_format;
	
	std::string gamma_plot_x_axis_title;
	std::string gamma_plot_y_axis_title;
	std::string pl_plot_x_axis_title;
	std::string pl_plot_y_axis_title;
	std::string qe_plot_x_axis_title;
	std::string qe_plot_y_axis_title;
	
	enum active_plot { LYPLOT_NONE, LYPLOT_GAMMA, LYPLOT_PL, LYPLOT_QE } active_plot;
	enum lyplot_status { LYPLOT_NULL, LYPLOT_OK, LYPLOT_NEEDS_REFRESH, LYPLOT_NEEDS_UPDATE };
	enum lyplot_status gamma_plot_status, pl_plot_status, qe_plot_status;
	
	Double_t gamma_plot_x_min, gamma_plot_x_max, gamma_plot_y_min, gamma_plot_y_max;
	Double_t pl_plot_x_min, pl_plot_x_max, pl_plot_y_min, pl_plot_y_max;
	Double_t qe_plot_x_min, qe_plot_x_max, qe_plot_y_min, qe_plot_y_max;
	
public:
	char GammaFileDelim() { return gamma_file_delim; };
	void SetGammaFileDelim(char delim) { gamma_file_delim = delim; };
	size_t GammaFileSkiplines() { return gamma_file_skiplines; };
	void SetGammaFileSkiplines(size_t nlines) { gamma_file_skiplines = nlines; };
	char PLFileDelim() { return pl_file_delim; };
	void SetPLFileDelim(char delim) { pl_file_delim = delim; };
	size_t PLFileSkiplines() { return pl_file_skiplines; };
	void SetPLFileSkiplines(size_t nlines) { pl_file_skiplines = nlines; };
	char QEFileDelim() { return qe_file_delim; };
	void SetQEFileDelim(char delim) { qe_file_delim = delim; };
	size_t QEFileSkiplines() { return qe_file_skiplines; };
	void SetQEFileSkiplines(size_t nlines) { qe_file_skiplines = nlines; };
	
	Double_t GammaPlotXMin() { return gamma_plot_x_min; };
	void SetGammaPlotXMin(Double_t value);
	Double_t GammaPlotXMax() { return gamma_plot_x_max; };
	void SetGammaPlotXMax(Double_t value);
	Double_t GammaPlotYMin() { return gamma_plot_y_min; };
	void SetGammaPlotYMin(Double_t value);
	Double_t GammaPlotYMax() { return gamma_plot_y_max; };
	void SetGammaPlotYMax(Double_t value);
	
	Double_t PLPlotXMin() { return pl_plot_x_min; };
	void SetPLPlotXMin(Double_t value);
	Double_t PLPlotXMax() { return pl_plot_x_max; };
	void SetPLPlotXMax(Double_t value);
	Double_t PLPlotYMin() { return pl_plot_y_min; };
	void SetPLPlotYMin(Double_t value);
	Double_t PLPlotYMax() { return pl_plot_y_max; };
	void SetPLPlotYMax(Double_t value);
	
	Double_t QEPlotXMin() { return qe_plot_x_min; };
	void SetQEPlotXMin(Double_t value);
	Double_t QEPlotXMax() { return qe_plot_x_max; };
	void SetQEPlotXMax(Double_t value);
	Double_t QEPlotYMin() { return qe_plot_y_min; };
	void SetQEPlotYMin(Double_t value);
	Double_t QEPlotYMax() { return qe_plot_y_max; };
	void SetQEPlotYMax(Double_t value);
	
	
private:
	TNtupleD *ReadDataFromGammaFile(const char *name, const char *path);
	TNtupleD *ReadDataFromPLFile(const char *name, const char *path);
	TNtupleD *ReadDataFromPLFile(const char *name, const char *path, Double_t xmin, Double_t xmax);
	TNtupleD *ReadDataFromQEFile(const char *name, const char *path);
	
	Int_t CreateNewGammaPlot();
	Int_t CreateNewPLPlot();
	Int_t CreateNewQEPlot();
	
	void FormatGammaPlot();
	void FormatPLPlot();
	void FormatQEPlot();
	
public:
	Int_t ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path, size_t qe_index);
	Int_t ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path, Double_t pl_xmin, Double_t pl_xmax, size_t qe_index);
	Int_t ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, size_t qe_index, size_t std_index);
	Int_t ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, Double_t pl_xmin, Double_t pl_xmax, size_t qe_index, size_t std_index);
	Int_t ReadNewQEData(const char *name, const char *path);
	
	void DrawGammaPlot();
	void DrawPLPlot();
	void DrawQEPlot();
	void DrawActive();
	
	Int_t NormalizePLPlot();
	Int_t CalculatePLDetectionEfficiencies();
	Int_t FindStandardComptonEdgePosition(size_t index, Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess);
	Int_t FindSampleComptonEdgePosition(size_t index, Double_t fit_start, Double_t fit_end, Double_t edge_pos_guess, Double_t edge_width_guess);
	void SetStandardLightYield(size_t index, Double_t value) { standards[index]->SetLightYield(value); };
	Int_t CalculateSampleLightYields();
	Double_t *GetSampleLightYields(size_t *n=NULL);
	
	static TGraph *CreateTGraphForGamma(const char *name, const char *path, TNtupleD **data_p=NULL);
	
};




#endif
