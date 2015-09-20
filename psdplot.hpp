#ifndef psdplot_hpp
#define psdplot_hpp

#include <iostream>
#include <string>

#include "TROOT.h"
#include "TNtupleD.h"
#include "TH1D.h"
#include "TH2D.h"

class PSD_plot {
	
public:
	PSD_plot(const char *path, const char *name, size_t skiplines);
	virtual ~PSD_plot();
	
private:
	std::string name;
	TNtupleD *data;
	TH1D *energy_calib;
	TH2D *plot;
	//std::string x_title;
	//std::string y_title;
	
	std::string file_read_format;
	char delim;
	
public:
	const char *GetName() { return name.c_str(); };
	TH1D *GetEnergyCalib() { return energy_calib; };
	TH2D *GetPlot() { return plot; };
	
	void DrawEnergyCalib() { energy_calib->Draw("AL"); };
	void DrawPlot() { plot->Draw("COLZ"); };

	void PrintName() { std::cout << name << std::endl; };
	
private:
	Int_t ReadDataFromFile(const char *path, size_t skiplines);
	Int_t CreateNewEnergyCalib();
	Int_t CreateNewPlot();
	
	
};



#endif