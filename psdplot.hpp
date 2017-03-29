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
	std::string figure_of_merit_name;
	std::string figure_of_merit_title;
	
	FormatManager *format_manager;
	TPad *pad;
	TNtupleD *data;
	TH1D *calibration;
	TH2D *plot;
	TPaletteAxis *palette;
	TF1 *compton_edge;
	TH1D *figure_of_merit;
	TF1 *figure_of_merit_peak1;
	TF1 *figure_of_merit_peak2;
	TF1 *figure_of_merit_fit;
	
	Double_t x_min, x_max;
	Double_t plot_y_min, plot_y_max;
	
	std::string file_read_format;
	char delim;
	Int_t plot_x_bins;
	Int_t plot_y_bins;
	Int_t calibration_bins;
	Int_t figure_of_merit_bins;
	
	struct histFormat1D calibration_format;
	struct histFormat2D plot_format;
	struct histFormat1D figure_of_merit_format;
	
	Bool_t is_calibrated;
	
	enum active_plot { PSDPLOT_NONE, PSDPLOT_PLOT, PSDPLOT_CALIBRATION, PSDPLOT_FIGUREOFMERIT } active_plot;
	Bool_t plot_needs_update;
	Bool_t calibration_needs_update;
	Bool_t figure_of_merit_needs_update;
	
	Double_t total_integral_threshold;
	Double_t total_integral_scaling_factor;
	Double_t figure_of_merit_threshold;
	
	Double_t compton_edge_position;
	Double_t alpha_peak_position;
	
	ENERGY_UNIT plot_energy_unit;
	
public:
	TH1D *GetCalibration() { return calibration; };
	TH2D *GetPlot() { return plot; };
	
	Double_t XMin(); //{ return x_min; };
	void SetXMin(Double_t value);
	Double_t XMax(); //{ return x_max; };
	void SetXMax(Double_t value);
	
	Double_t PlotYMin() { return plot_y_min; };
	void SetPlotYMin(Double_t value);
	Double_t PlotYMax() { return plot_y_max; };
	void SetPlotYMax(Double_t value);
	
	ENERGY_UNIT PlotEnergyUnit() { return plot_energy_unit; };
	void SetPlotEnergyUnit(ENERGY_UNIT unit);
	
	Double_t FigureOfMeritThreshold() { return figure_of_merit_threshold / PlotEnergyUnitValue(); };
	void SetFigureOfMeritThreshold(Double_t energy);
	
	Int_t PlotXBins() { return plot_x_bins; };
	void SetPlotXBins(Int_t value);
	Int_t PlotYBins() { return plot_y_bins; };
	void SetPlotYBins(Int_t value);
	Int_t CalibrationBins() { return calibration_bins; };
	void SetCalibrationBins(Int_t value);
	Int_t FigureOfMeritBins() { return figure_of_merit_bins; };
	void SetFigureOfMeritBins(Int_t value);
	
	void DrawCalibration();
	void DrawPlot();
	void DrawFigureOfMerit();
	void DrawActive();
	
	enum active_plot GetActivePlot() { return active_plot; };
	
	Double_t ComptonEdgePosition() { return compton_edge_position; };
	Double_t ComptonEdgeEnergy() { return compton_edge_position * total_integral_scaling_factor; };
	std::string ComptonEdgeEnergyString();
	
	Double_t AlphaPeakPosition() { return alpha_peak_position; };
	Double_t AlphaPeakEnergy() { return alpha_peak_position * total_integral_scaling_factor; };
	std::string AlphaPeakEnergyString();
	
private:
	Int_t ReadDataFromFile(const char *path, size_t skiplines);
	Int_t CreateNewCalibration();
	Int_t CreateNewPlot();
	Int_t CreateNewFigureOfMerit();
	
	void FormatPlot();
	void FormatCalibration();
	void FormatFigureOfMerit();
	
	Double_t PlotEnergyUnitValue() { return UNITS::GetEnergyUnitValue(plot_energy_unit); };
	std::string PlotEnergyUnitString() { return UNITS::GetEnergyUnitString(plot_energy_unit); };
	
public:
	void ScaleTotalIntegralData(Double_t value);
	
	void ScaleCalibration(Double_t value) { calibration->Scale(value); };
	
	Int_t Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy);
	Int_t Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess);
	Int_t Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess, Double_t alpha_pos_guess, Double_t alpha_width_guess);
	Int_t Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess, Double_t edge_height_guess, Double_t alpha_pos_guess, Double_t alpha_width_guess, Double_t alpha_height_guess);
	
	Int_t CalculateFigureOfMerit(Double_t peak_cutoff, Double_t *fom=NULL);
	Int_t CalculateFigureOfMerit(Double_t fit_start, Double_t fit_end, Double_t peak_cutoff, Double_t *fom=NULL);
	Int_t CalculateFigureOfMerit(Double_t c1_g, Double_t mean1_g, Double_t sigma1_g, Double_t c2_g, Double_t mean2_g, Double_t sigma2_g, Double_t *fom=NULL);
	Int_t CalculateFigureOfMerit(Double_t fit_start, Double_t fit_end, Double_t c1_g, Double_t mean1_g, Double_t sigma1_g, Double_t c2_g, Double_t mean2_g, Double_t sigma2_g, Double_t *fom=NULL);
	Int_t GetFigureOfMeritFitParameters(Double_t *param_array);
	
	void ReloadFormats();
};



#endif