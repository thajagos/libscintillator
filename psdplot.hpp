#ifndef psdplot_hpp
#define psdplot_hpp

#include <iostream>
#include <string>

#include "TROOT.h"
#include "TNtupleD.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TPaletteAxis.h"
#include "TF1.h"

#include "format.hpp"
#include "units.hpp"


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
	TF1 *compton_edge;
	
	Double_t x_min, x_max;
	Double_t plot_y_min, plot_y_max;
	
	std::string file_read_format;
	char delim;
	Int_t plot_x_bins;
	Int_t plot_y_bins;
	Int_t calib_bins;
	
	struct histFormat1D calibration_format;
	struct histFormat2D plot_format;
	
	Bool_t is_calibrated;
	
	enum active_plot {PSDPLOT_NONE, PSDPLOT_PLOT, PSDPLOT_CALIBRATION} active_plot;
	Bool_t plot_needs_update;
	Bool_t calibration_needs_update;
	
	Double_t total_integral_threshold;
	Double_t total_integral_scaling_factor;
	
	Double_t compton_edge_position;
	
	ENERGY_UNIT plot_energy_unit;
	
public:
	TH1D *GetCalibration() { return calibration; };
	TH2D *GetPlot() { return plot; };
	
	Double_t XMin() { return x_min; };
	void SetXMin(Double_t value);
	Double_t XMax() { return x_max; };
	void SetXMax(Double_t value);
	
	Double_t PlotYMin() { return plot_y_min; };
	void SetPlotYMin(Double_t value);
	Double_t PlotYMax() { return plot_y_max; };
	void SetPlotYMax(Double_t value);
	
	ENERGY_UNIT PlotEnergyUnit() { return plot_energy_unit; };
	void SetPlotEnergyUnit(ENERGY_UNIT unit);
	
	void DrawCalibration();
	void DrawPlot();
	void DrawActive();
	
	enum active_plot GetActivePlot() { return active_plot; };
	
	Double_t ComptonEdgePosition() { return compton_edge_position * total_integral_scaling_factor; };
	
private:
	Int_t ReadDataFromFile(const char *path, size_t skiplines);
	Int_t CreateNewCalibration();
	Int_t CreateNewPlot();
	
	void FormatPlot();
	void FormatCalibration();
	
	Double_t PlotEnergyUnitValue() { return UNITS::GetEnergyUnitValue(plot_energy_unit); };
	std::string PlotEnergyUnitString() { return UNITS::GetEnergyUnitString(plot_energy_unit); };
	
public:
	void ScaleTotalIntegralData(Double_t value);
	
	void ScaleCalibration(Double_t value) { calibration->Scale(value); };
	
	Int_t Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy);
};



#endif