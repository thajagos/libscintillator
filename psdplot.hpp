#ifndef psdplot_hpp
#define psdplot_hpp

#include <iostream>
#include <string>

#include "TROOT.h"
#include "TNtupleD.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TPaletteAxis.h"

#include "format.hpp"


class PSD_plot {
	
public:
	PSD_plot(TPad *pad, const char *path, const char *name, size_t skiplines, FormatManager *fm = NULL);
	virtual ~PSD_plot();
	
private:
	std::string data_name;
	std::string calibration_name;
	std::string calibration_title;
	std::string plot_name;
	std::string plot_title;
	
	TPad *pad;
	TNtupleD *data;
	TH1D *calibration;
	TH2D *plot;
	TPaletteAxis *palette;
	
	Double_t x_min, x_max;
	Double_t plot_y_min, plot_y_max;
	
	std::string file_read_format;
	char delim;
	Int_t plot_x_bins;
	Int_t plot_y_bins;
	
	struct histFormat1D calibration_format;
	struct histFormat2D plot_format;
	
	Bool_t is_calibrated;
	
	enum {PSDPLOT_PLOT, PSDPLOT_CALIBRATION} active_plot;
	Bool_t plot_is_drawn;
	
	Double_t total_integral_threshold;
	Double_t total_integral_scaling_factor;
	
	
public:
	TH1D *GetCalibration() { return calibration; };
	TH2D *GetPlot() { return plot; };
	
	Double_t XMin() { return x_min; };
	void SetXMin(Double_t value);
	Double_t XMax() { return x_max; };
	void SetXMax(Double_t value);
	
	void DrawEnergyCalib();
	void DrawPlot();
	
private:
	Int_t ReadDataFromFile(const char *path, size_t skiplines);
	Int_t CreateNewCalibration();
	Int_t CreateNewPlot();
	
public:
	void FormatPlot();
	
	void ScaleTotalIntegralData(Double_t value);
	
	
};



#endif