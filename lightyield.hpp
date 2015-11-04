#ifndef lightyield_hpp
#define lightyield_hpp

#include <string>
#include <vector>

#include "TROOT.h"
#include "TGraph.h"
#include "TMultiGraph.h"
#include "TNtupleD.h"

#include "format.hpp"

/*
struct LYData {
	TNtupleD *GammaData;
	TGraph *GammaGraph;
	TNtupleD *PLData;
	TGraph *PLGraph;
};
*/

class LYStandard {
	friend class LightYieldPlot;
	
public:
	LYStandard();
	LYStandard(TNtupleD *gamma_data, TNtupleD *pl_data);
	virtual ~LYStandard();
	
protected:
	TNtupleD *gammaData;
	TGraph *gammaGraph;
	TNtupleD *PLData;
	TGraph *PLGraph;
	
};

class LYSample : public LYStandard {
	friend class LightYieldPlot;
	
public:
	LYSample();
	LYSample(TNtupleD *gamma_data, TNtupleD *pl_data, LYStandard *standard);
	virtual ~LYSample();
	
private:
	LYStandard *standard;
	
	
};



class LightYieldPlot {
	
public:
	LightYieldPlot();
	virtual ~LightYieldPlot();
	
private:
	TMultiGraph *plot;
	/*
	std::vector<struct LYData> standards;
	std::vector<struct LYData> samples;
	*/
	std::vector<LYStandard> standards;
	std::vector<LYSample> samples;
	
	std::string gamma_file_read_format;
	char gamma_file_delim;
	size_t gamma_file_skiplines;
	std::string pl_file_read_format;
	char pl_file_delim;
	size_t pl_file_skiplines;
	
	
private:
	TNtupleD *ReadDataFromGammaFile(const char *path);
	TNtupleD *ReadDataFromPLFile(const char *path);
	//struct LYData ReadNewLYData(const char *gamma_path, const char *pl_path);
	
public:
	Int_t ReadNewStandard(const char *gamma_path, const char *pl_path);
	Int_t ReadNewSample(const char *gamma_path, const char *pl_path, size_t std_index);
	
	
	
	
};




#endif
