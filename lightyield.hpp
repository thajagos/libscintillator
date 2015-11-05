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
	
public:
	void DrawGammaGraph();
	void DrawPLGraph();
	
private:
	Int_t CreateNewGammaGraph();
	Int_t CreateNewPLGraph();
	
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
	
	
private:
	TNtupleD *ReadDataFromGammaFile(const char *name, const char *path);
	TNtupleD *ReadDataFromPLFile(const char *name, const char *path);
	
	Int_t CreateNewGammaPlot();
	Int_t CreateNewPLPlot();
	
public:
	Int_t ReadNewStandard(const char *name, const char *gamma_path, const char *pl_path);
	Int_t ReadNewSample(const char *name, const char *gamma_path, const char *pl_path, size_t std_index);
	
	void DrawGammaGraphs();
	void DrawPLGraphs();
	
	void DrawGammaPlot();
	void DrawPLPlot();
	
	
	
	
};




#endif
