#include "psdplot.hpp"

#include <fstream>
#include <iostream>
#include <sstream>


PSD_plot::PSD_plot(TPad *pad, const char *path, const char *name, size_t skiplines, FormatManager *fm) :
	data_name(name),
	calibration_name(name),
	calibration_title("; Total Integral; Counts"),
	plot_name(name),
	plot_title("; Total Integral; Q_{Tail} / Q_{Total}"),
	//plot_title("; Energy (keV-ee); Q_{Tail} / Q_{Total}"),
	figure_of_merit_name(name),
	figure_of_merit_title("; Q_{Tail} / Q_{Total}; Counts"),
	format_manager(fm),
	pad(pad),
	data(NULL),
	calibration(NULL),
	plot(NULL),
	palette(NULL),
	compton_edge(NULL),
	figure_of_merit(NULL),
	figure_of_merit_peak1(NULL),
	figure_of_merit_peak2(NULL),
	figure_of_merit_fit(NULL),
	plot_y_min(0.0),
	plot_y_max(1.0),
	file_read_format("i:j:height:total:slow:cc"),
	delim(','),
	plot_x_bins(350),
	plot_y_bins(350),
	calibration_bins(100),
	figure_of_merit_bins(250),
	is_calibrated(kFALSE),
	plot_needs_update(kFALSE),
	calibration_needs_update(kFALSE),
	figure_of_merit_needs_update(kFALSE),
	total_integral_threshold(0.0),
	total_integral_scaling_factor(1.0),
	figure_of_merit_threshold(0.0),
	compton_edge_position(NAN),
	alpha_peak_position(NAN),
	plot_energy_unit(UNIT_keV) {
	
	data_name.append("_data");
	calibration_name.append("_calibration");
	plot_name.append("_plot");
	figure_of_merit_name.append("_figure_of_merit");
	
	ReadDataFromFile(path, skiplines);
	
	x_min = data->GetMinimum("total");
	x_max = data->GetMaximum("total");
	
	
	if (fm != NULL) {
		calibration_format = fm->HistFormat1D();
		plot_format = fm->HistFormat2D();
		figure_of_merit_format = fm->HistFormat1D();
	} else {
		calibration_format = FormatManager::DefaultHistFormat1D();
		plot_format = FormatManager::DefaultHistFormat2D();
		figure_of_merit_format = FormatManager::DefaultHistFormat1D();
	}
	
	active_plot = PSDPLOT_NONE;
}

PSD_plot::~PSD_plot() {
	delete data;
	delete calibration;
	delete plot;
	delete compton_edge;
	delete figure_of_merit;
	delete figure_of_merit_peak1;
	delete figure_of_merit_peak2;
	delete figure_of_merit_fit;
}

void PSD_plot::DrawCalibration() {
	
	if (calibration == NULL || calibration_needs_update == kTRUE) {
		CreateNewCalibration();
	}
	
	active_plot = PSDPLOT_CALIBRATION;
	calibration->Draw("L");
	
	if (compton_edge != NULL) {
		compton_edge->Draw("LSAME");
	}
}

void PSD_plot::DrawPlot() {
	
	if (plot == NULL || plot_needs_update == kTRUE) {
		CreateNewPlot();
	}
	
	active_plot = PSDPLOT_PLOT;
	plot->Draw("COLZ");
}

void PSD_plot::DrawFigureOfMerit() {
	if (figure_of_merit == NULL || figure_of_merit_needs_update == kTRUE) {
		CreateNewFigureOfMerit();
	}
	
	active_plot = PSDPLOT_FIGUREOFMERIT;
	figure_of_merit->Draw();
	
	/*
	if (figure_of_merit_peak1 != NULL) {
		std::cout << "Drawing Peak 1" << std::endl;
		figure_of_merit_peak1->Draw("LSAME");
	}
	if (figure_of_merit_peak2 != NULL) {
		std::cout << "Drawing Peak 2" << std::endl;
		figure_of_merit_peak2->Draw("LSAME");
	}
	*/
	if (figure_of_merit_fit != NULL) {
		figure_of_merit_fit->Draw("LSAME");
	}
}

void PSD_plot::DrawActive() {
	if (active_plot == PSDPLOT_PLOT && plot_needs_update == kTRUE) {
		DrawPlot();
	} else if (active_plot == PSDPLOT_CALIBRATION && calibration_needs_update == kTRUE) {
		DrawCalibration();
	} else if (active_plot == PSDPLOT_FIGUREOFMERIT && figure_of_merit_needs_update == kTRUE) {
		DrawFigureOfMerit();
	}
}

Double_t PSD_plot::XMin() {
	if (is_calibrated == kFALSE) {
		return x_min * total_integral_scaling_factor;
	} else {
		return x_min * total_integral_scaling_factor / PlotEnergyUnitValue();
	}
}

void PSD_plot::SetXMin(Double_t value) {
	
	if (is_calibrated == kFALSE) {
		x_min = value;	
	} else {
		x_min = value / total_integral_scaling_factor;
	}
	
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
}

Double_t PSD_plot::XMax() {
	if (is_calibrated == kFALSE) {
		return x_max * total_integral_scaling_factor;
	} else {
		return x_max * total_integral_scaling_factor / PlotEnergyUnitValue();
	}
}

void PSD_plot::SetXMax(Double_t value) {
	
	if (is_calibrated == kFALSE) {
		x_max = value;	
	} else {
		x_max = value / total_integral_scaling_factor;
	}
	
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetPlotYMin(Double_t value) {
	plot_y_min = value;
	plot_needs_update = kTRUE;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetPlotYMax(Double_t value) {
	plot_y_max = value;
	plot_needs_update = kTRUE;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetPlotEnergyUnit(ENERGY_UNIT unit) {
	plot_energy_unit = unit;
	plot_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetFigureOfMeritThreshold(Double_t energy) {
	figure_of_merit_threshold = energy;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetPlotXBins(Int_t value) {
	plot_x_bins = value;
	plot_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetPlotYBins(Int_t value) {
	plot_y_bins = value;
	plot_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetCalibrationBins(Int_t value) {
	calibration_bins = value;
	calibration_needs_update = kTRUE;
	DrawActive();
}

void PSD_plot::SetFigureOfMeritBins(Int_t value) {
	figure_of_merit_bins = value;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}

std::string PSD_plot::ComptonEdgeEnergyString() {
	std::stringstream output;
	output << ComptonEdgeEnergy() / PlotEnergyUnitValue() << " " << PlotEnergyUnitString();
	return output.str();
}

std::string PSD_plot::AlphaPeakEnergyString() {
	std::stringstream output;
	output << AlphaPeakEnergy() / PlotEnergyUnitValue() << " " << PlotEnergyUnitString();
	return output.str();
}

Int_t PSD_plot::ReadDataFromFile(const char *path, size_t skiplines) {
	
	std::ifstream input(path);
	if (!input) {
		std::cerr << "Error: could not open file for path: " << path << std::endl;
		return -1;
	}
	
	for (size_t i = 0; i < skiplines; i++) {
		std::string line;
		getline(input, line);
	}
	
	delete data;
	data = new TNtupleD(data_name.c_str(), data_name.c_str(), file_read_format.c_str());
	data->ReadStream(input, NULL, delim);

	return 0;
}

Int_t PSD_plot::CreateNewCalibration() {
	
	delete calibration;
	calibration = new TH1D(calibration_name.c_str(), calibration_title.c_str(), calibration_bins, x_min, x_max);
	
	// Step through data and find each value to fill into the calibration plot
	Long64_t datasize = data->GetEntries();
	Double_t total;
	data->SetBranchAddress("total", &total);
	for (int i = 1; i <= datasize; i++) {
		data->GetEntry(i);
		if (total >= total_integral_threshold) {
			calibration->Fill(total);
		}
	}
	data->ResetBranchAddresses();
	
	FormatCalibration();
	
	calibration_needs_update = kFALSE;
	
	return 0;
}

Int_t PSD_plot::CreateNewPlot() {
	
	delete plot;
	
	if (is_calibrated == kFALSE) {
		plot_title = "; Total Integral; Q_{Tail} / Q_{Total}";
	} else {
		plot_title = "; Energy (" + PlotEnergyUnitString() + "-ee); Q_{Tail} / Q_{Total}";
	}
	
	/*
	if (is_calibrated == kTRUE) {
		plot = new TH2D(plot_name.c_str(), plot_title.c_str(), plot_x_bins, x_min * total_integral_scaling_factor / PlotEnergyUnitValue(), x_max * total_integral_scaling_factor / PlotEnergyUnitValue(), plot_y_bins, plot_y_min, plot_y_max);
	} else {
		plot = new TH2D(plot_name.c_str(), plot_title.c_str(), plot_x_bins, x_min * total_integral_scaling_factor, x_max * total_integral_scaling_factor, plot_y_bins, plot_y_min, plot_y_max);
	}
	*/
	
	if (is_calibrated == kTRUE) {
		plot = new TH2D(plot_name.c_str(), plot_title.c_str(), plot_x_bins, XMin(), XMax(), plot_y_bins, plot_y_min, plot_y_max);
	} else {
		plot = new TH2D(plot_name.c_str(), plot_title.c_str(), plot_x_bins, XMin(), XMax(), plot_y_bins, plot_y_min, plot_y_max);
	}
	
	
	
	
	
	// Step through data and calculate each value to fill into the plot
	Long64_t datasize = data->GetEntries();
	Double_t total, cc;
	data->SetBranchAddress("total", &total);
	data->SetBranchAddress("cc", &cc);
	for (int i = 1; i <= datasize; i++) {
		data->GetEntry(i);
		if (total >= total_integral_threshold) {
			if (is_calibrated == kTRUE) {
				plot->Fill(total * total_integral_scaling_factor / PlotEnergyUnitValue(), cc);
			} else {
				plot->Fill(total * total_integral_scaling_factor, cc);
			}
		}
	}
	data->ResetBranchAddresses();
	
	// Format the plot
	FormatPlot();
	
	plot->Draw("COLZ");
	pad->Update();
	
	/*
	// Find the x & y NDC coordinates of the edge of the histogram
	Double_t ndc_x_max = (x_max - pad->GetX1()) / (pad->GetX2() - pad->GetX1());
	Double_t ndc_y_min = (plot_y_min - pad->GetX1()) / (pad->GetX2() - pad->GetX1());
	Double_t ndc_y_max = (plot_y_max - pad->GetX1()) / (pad->GetX2() - pad->GetX1());
	*/
	
	// Find the x & y pixel coordinates of the edge of the histogram
	Int_t px_max;
	if (is_calibrated == kTRUE) {
		px_max = pad->XtoPixel(x_max * total_integral_scaling_factor / PlotEnergyUnitValue());
	} else {
		px_max = pad->XtoPixel(x_max * total_integral_scaling_factor);
	}
	//Int_t py_min = pad->YtoPixel(y_min);
	//Int_t py_max = pad->YtoPixel(y_max);
	
	// Calculate the palette x coordinates
	Double_t pal_x_min = pad->PixeltoX(px_max + plot_format.paletteMargin);
	Double_t pal_x_max = pad->PixeltoX(px_max + plot_format.paletteMargin + plot_format.paletteWidth);
	//Double_t pal_y_min = pad->PixeltoY(py_min);
	//Double_t pal
	
	
	
	
	
	
	
	
	/***********************************************/
	/************* CONTINUE HERE!!!!!***************/
	/***********************************************/
	
	
	
	
	/*
	// Create the palette
	//palette = new TPaletteAxis(x_max + plot_format.paletteMargin, plot_y_min, x_max + plot_format.paletteMargin + plot_format.paletteWidth, plot_y_max, plot);
	palette = new TPaletteAxis(pal_x_min, plot_y_min, pal_x_max, plot_y_max, plot);
	plot->GetListOfFunctions()->Add(palette, "palette");
	*/
	
	/*
	plot->Draw("COLZ");
	canvas->Update();
	*/
	
	palette = (TPaletteAxis *) plot->GetListOfFunctions()->FindObject("palette");
	if (palette == NULL) {
		std::cout << "palette is NULL!!!" << std::endl;
	} else {
		palette->SetX1(pal_x_min);
		palette->SetX2(pal_x_max);
		palette->SetY1(plot_y_min);
		palette->SetY2(plot_y_max);
	}
	
	
	
	
	plot_needs_update = kFALSE;
	
	return 0;
}

Int_t PSD_plot::CreateNewFigureOfMerit() {
	
	delete figure_of_merit;
	figure_of_merit = new TH1D(figure_of_merit_name.c_str(), figure_of_merit_title.c_str(), figure_of_merit_bins, plot_y_min, plot_y_max);
	
	// Step through data and find each value to fill into the figure of merit plot
	Long64_t datasize = data->GetEntries();
	Double_t total, cc;
	data->SetBranchAddress("total", &total);
	data->SetBranchAddress("cc", &cc);
	for (int i = 1; i <= datasize; i++) {
		data->GetEntry(i);
		if(total * total_integral_scaling_factor >= figure_of_merit_threshold) {
			figure_of_merit->Fill(cc);	
		}
	}
	data->ResetBranchAddresses();
	
	FormatFigureOfMerit();
	
	figure_of_merit_needs_update = kFALSE;
	
	return 0;
}

void PSD_plot::FormatPlot() {
	
	plot->SetStats(plot_format.setStats);
	plot->SetLineWidth(plot_format.lineWidth);
	plot->SetLineColor(plot_format.lineColor);
	
	// Format the X Axis
	plot->GetXaxis()->SetDecimals(plot_format.xAxisFormat.setDecimals);
	plot->GetXaxis()->CenterTitle(plot_format.xAxisFormat.centerTitle);
	plot->GetXaxis()->SetLabelFont(plot_format.xAxisFormat.labelFont);
	plot->GetXaxis()->SetLabelSize(plot_format.xAxisFormat.labelSize);
	plot->GetYaxis()->SetLabelOffset(plot_format.xAxisFormat.labelOffset);
	plot->GetXaxis()->SetTitleFont(plot_format.xAxisFormat.titleFont);
	plot->GetXaxis()->SetTitleSize(plot_format.xAxisFormat.titleSize);
	plot->GetXaxis()->SetTitleOffset(plot_format.xAxisFormat.titleOffset);
	plot->GetXaxis()->SetNdivisions(plot_format.xAxisFormat.primaryDiv + 100*plot_format.xAxisFormat.secondaryDiv + 10000*plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	plot->GetYaxis()->SetDecimals(plot_format.yAxisFormat.setDecimals);
	plot->GetYaxis()->CenterTitle(plot_format.yAxisFormat.centerTitle);
	plot->GetYaxis()->SetLabelFont(plot_format.yAxisFormat.labelFont);
	plot->GetYaxis()->SetLabelSize(plot_format.yAxisFormat.labelSize);
	plot->GetYaxis()->SetLabelOffset(plot_format.yAxisFormat.labelOffset);
	plot->GetYaxis()->SetTitleFont(plot_format.yAxisFormat.titleFont);
	plot->GetYaxis()->SetTitleSize(plot_format.yAxisFormat.titleSize);
	plot->GetYaxis()->SetTitleOffset(plot_format.yAxisFormat.titleOffset);
	plot->GetYaxis()->SetNdivisions(plot_format.yAxisFormat.primaryDiv + 100*plot_format.yAxisFormat.secondaryDiv + 10000*plot_format.yAxisFormat.tertiaryDiv, kTRUE);
	
	// Format the palette
	plot->GetZaxis()->SetDecimals(plot_format.paletteAxisFormat.setDecimals);
	plot->GetZaxis()->CenterTitle(plot_format.paletteAxisFormat.centerTitle);
	plot->GetZaxis()->SetLabelFont(plot_format.paletteAxisFormat.labelFont);
	plot->GetZaxis()->SetLabelSize(plot_format.paletteAxisFormat.labelSize);
	plot->GetZaxis()->SetLabelOffset(plot_format.paletteAxisFormat.labelOffset);
	plot->GetZaxis()->SetTitleFont(plot_format.paletteAxisFormat.titleFont);
	plot->GetZaxis()->SetTitleSize(plot_format.paletteAxisFormat.titleSize);
	plot->GetZaxis()->SetTitleOffset(plot_format.paletteAxisFormat.titleOffset);
	plot->GetZaxis()->SetNdivisions(plot_format.paletteAxisFormat.primaryDiv, kTRUE);
}

void PSD_plot::FormatCalibration() {
	
	calibration->SetStats(plot_format.setStats);
	calibration->SetLineWidth(plot_format.lineWidth);
	calibration->SetLineColor(plot_format.lineColor);
	
	// Format the X Axis
	calibration->GetXaxis()->SetDecimals(plot_format.xAxisFormat.setDecimals);
	calibration->GetXaxis()->CenterTitle(plot_format.xAxisFormat.centerTitle);
	calibration->GetXaxis()->SetLabelFont(plot_format.xAxisFormat.labelFont);
	calibration->GetXaxis()->SetLabelSize(plot_format.xAxisFormat.labelSize);
	calibration->GetYaxis()->SetLabelOffset(plot_format.xAxisFormat.labelOffset);
	calibration->GetXaxis()->SetTitleFont(plot_format.xAxisFormat.titleFont);
	calibration->GetXaxis()->SetTitleSize(plot_format.xAxisFormat.titleSize);
	calibration->GetXaxis()->SetTitleOffset(plot_format.xAxisFormat.titleOffset);
	calibration->GetXaxis()->SetNdivisions(plot_format.xAxisFormat.primaryDiv + 100*plot_format.xAxisFormat.secondaryDiv + 10000*plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	calibration->GetYaxis()->SetDecimals(plot_format.yAxisFormat.setDecimals);
	calibration->GetYaxis()->CenterTitle(plot_format.yAxisFormat.centerTitle);
	calibration->GetYaxis()->SetLabelFont(plot_format.yAxisFormat.labelFont);
	calibration->GetYaxis()->SetLabelSize(plot_format.yAxisFormat.labelSize);
	calibration->GetYaxis()->SetLabelOffset(plot_format.yAxisFormat.labelOffset);
	calibration->GetYaxis()->SetTitleFont(plot_format.yAxisFormat.titleFont);
	calibration->GetYaxis()->SetTitleSize(plot_format.yAxisFormat.titleSize);
	calibration->GetYaxis()->SetTitleOffset(plot_format.yAxisFormat.titleOffset);
	calibration->GetYaxis()->SetNdivisions(plot_format.yAxisFormat.primaryDiv + 100*plot_format.yAxisFormat.secondaryDiv + 10000*plot_format.yAxisFormat.tertiaryDiv, kTRUE);
}

void PSD_plot::FormatFigureOfMerit() {
	
	figure_of_merit->SetStats(plot_format.setStats);
	figure_of_merit->SetLineWidth(plot_format.lineWidth);
	figure_of_merit->SetLineColor(plot_format.lineColor);
	
	// Format the X Axis
	figure_of_merit->GetXaxis()->SetDecimals(plot_format.xAxisFormat.setDecimals);
	figure_of_merit->GetXaxis()->CenterTitle(plot_format.xAxisFormat.centerTitle);
	figure_of_merit->GetXaxis()->SetLabelFont(plot_format.xAxisFormat.labelFont);
	figure_of_merit->GetXaxis()->SetLabelSize(plot_format.xAxisFormat.labelSize);
	figure_of_merit->GetYaxis()->SetLabelOffset(plot_format.xAxisFormat.labelOffset);
	figure_of_merit->GetXaxis()->SetTitleFont(plot_format.xAxisFormat.titleFont);
	figure_of_merit->GetXaxis()->SetTitleSize(plot_format.xAxisFormat.titleSize);
	figure_of_merit->GetXaxis()->SetTitleOffset(plot_format.xAxisFormat.titleOffset);
	figure_of_merit->GetXaxis()->SetNdivisions(plot_format.xAxisFormat.primaryDiv + 100*plot_format.xAxisFormat.secondaryDiv + 10000*plot_format.xAxisFormat.tertiaryDiv,kTRUE);
	
	// Format the Y-Axis
	figure_of_merit->GetYaxis()->SetDecimals(plot_format.yAxisFormat.setDecimals);
	figure_of_merit->GetYaxis()->CenterTitle(plot_format.yAxisFormat.centerTitle);
	figure_of_merit->GetYaxis()->SetLabelFont(plot_format.yAxisFormat.labelFont);
	figure_of_merit->GetYaxis()->SetLabelSize(plot_format.yAxisFormat.labelSize);
	figure_of_merit->GetYaxis()->SetLabelOffset(plot_format.yAxisFormat.labelOffset);
	figure_of_merit->GetYaxis()->SetTitleFont(plot_format.yAxisFormat.titleFont);
	figure_of_merit->GetYaxis()->SetTitleSize(plot_format.yAxisFormat.titleSize);
	figure_of_merit->GetYaxis()->SetTitleOffset(plot_format.yAxisFormat.titleOffset);
	figure_of_merit->GetYaxis()->SetNdivisions(plot_format.yAxisFormat.primaryDiv + 100*plot_format.yAxisFormat.secondaryDiv + 10000*plot_format.yAxisFormat.tertiaryDiv, kTRUE);
}

void PSD_plot::ScaleTotalIntegralData(Double_t value) {
	total_integral_scaling_factor = value;
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}

Int_t PSD_plot::Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy) {
	
	if (calibration == NULL || calibration_needs_update == kTRUE) {
		CreateNewCalibration();
	}
	
	Double_t compton_edge_energy = gamma_energy - gamma_energy / (1 + gamma_energy/(0.511*MeV)*2);
	
	std::cout << "Energy of the Compton Edge is: " << compton_edge_energy / PlotEnergyUnitValue() << " " << PlotEnergyUnitString() << std::endl;
	
	delete compton_edge;
	compton_edge = new TF1("compton_edge", "[0] + [1] * ROOT::Math::erfc([2] * (x - [3]))", fit_start, fit_end);
	
	Double_t par[4];
	calibration->Fit(compton_edge, "RN");
	compton_edge->GetParameters(&par[0]);
	
	compton_edge_position = par[3];
	alpha_peak_position = NAN;
	
	std::cout << "Position of the Compton Edge is: " << compton_edge_position << std::endl;
	
	total_integral_scaling_factor = compton_edge_energy / compton_edge_position;
	
	is_calibrated = kTRUE;
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
	
	return 0;
}

Int_t PSD_plot::Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess) {
	
	if (calibration == NULL || calibration_needs_update == kTRUE) {
		CreateNewCalibration();
	}
	
	Double_t compton_edge_energy = gamma_energy - gamma_energy / (1 + gamma_energy/(0.511*MeV)*2);
	
	std::cout << "Energy of the Compton Edge is: " << compton_edge_energy / PlotEnergyUnitValue() << " " << PlotEnergyUnitString() << std::endl;
	
	delete compton_edge;
	compton_edge = new TF1("compton_edge", "[0] + [1] * ROOT::Math::erfc(1/[2] * (x - [3]))", fit_start, fit_end);
	compton_edge->SetParNames("Constant", "Edge_Height", "Edge_Width", "Edge_Pos");
	compton_edge->SetParameter("Edge_Width", edge_width_guess);
	compton_edge->SetParameter("Edge_Pos", edge_pos_guess);
	
	Double_t par[4];
	calibration->Fit(compton_edge, "RN");
	compton_edge->GetParameters(&par[0]);
	
	compton_edge_position = par[3];
	alpha_peak_position = NAN;
	
	std::cout << "Position of the Compton Edge is: " << compton_edge_position << std::endl;
	
	total_integral_scaling_factor = compton_edge_energy / compton_edge_position;
	
	is_calibrated = kTRUE;
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
	
	return 0;;
}

Int_t PSD_plot::Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess, Double_t alpha_pos_guess, Double_t alpha_width_guess) {
	
	if (calibration == NULL || calibration_needs_update == kTRUE) {
		CreateNewCalibration();
	}
	
	Double_t compton_edge_energy = gamma_energy - gamma_energy / (1 + gamma_energy/(0.511*MeV)*2);
	
	std::cout << "Energy of the Compton Edge is: " << compton_edge_energy / PlotEnergyUnitValue() << " " << PlotEnergyUnitString() << std::endl;
	
	delete compton_edge;
	compton_edge = new TF1("compton_edge", "[0] + [1] * ROOT::Math::erfc(1/[2] * (x - [3])) + gaus(4)", fit_start, fit_end);
	compton_edge->SetParNames("Constant", "Edge_Height", "Edge_Width", "Edge_Pos", "Alpha_Height", "Alpha_Pos", "Alpha_Width");
	compton_edge->SetParameter("Edge_Width", edge_width_guess);
	compton_edge->SetParameter("Edge_Pos", edge_pos_guess);
	compton_edge->SetParameter("Alpha_Pos", alpha_pos_guess);
	compton_edge->SetParameter("Alpha_Width", alpha_width_guess);
	
	Double_t par[7];
	calibration->Fit(compton_edge, "RN");
	compton_edge->GetParameters(&par[0]);
	
	compton_edge_position = par[3];
	alpha_peak_position = par[5];
	
	std::cout << "Position of the Compton Edge is: " << compton_edge_position << std::endl;
	
	total_integral_scaling_factor = compton_edge_energy / compton_edge_position;
	
	is_calibrated = kTRUE;
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
	
	return 0;
}

Int_t PSD_plot::Calibrate(Double_t fit_start, Double_t fit_end, Double_t gamma_energy, Double_t edge_pos_guess, Double_t edge_width_guess, Double_t edge_height_guess, Double_t alpha_pos_guess, Double_t alpha_width_guess, Double_t alpha_height_guess) {
	
	if (calibration == NULL || calibration_needs_update == kTRUE) {
		CreateNewCalibration();
	}
	
	Double_t compton_edge_energy = gamma_energy - gamma_energy / (1 + gamma_energy/(0.511*MeV)*2);
	
	std::cout << "Energy of the Compton Edge is: " << compton_edge_energy / PlotEnergyUnitValue() << " " << PlotEnergyUnitString() << std::endl;
	
	delete compton_edge;
	compton_edge = new TF1("compton_edge", "[0] + [1] * ROOT::Math::erfc(1/[2] * (x - [3])) + gaus(4)", fit_start, fit_end);
	compton_edge->SetParNames("Constant", "Edge_Height", "Edge_Width", "Edge_Pos", "Alpha_Height", "Alpha_Pos", "Alpha_Width");
	compton_edge->SetParameter("Edge_Height", edge_height_guess);
	compton_edge->SetParameter("Edge_Width", edge_width_guess);
	compton_edge->SetParameter("Edge_Pos", edge_pos_guess);
	compton_edge->SetParameter("Alpha_Height", alpha_height_guess);
	compton_edge->SetParameter("Alpha_Pos", alpha_pos_guess);
	compton_edge->SetParameter("Alpha_Width", alpha_width_guess);
	
	Double_t par[7];
	calibration->Fit(compton_edge, "RN");
	compton_edge->GetParameters(&par[0]);
	
	compton_edge_position = par[3];
	alpha_peak_position = par[5];
	
	std::cout << "Position of the Compton Edge is: " << compton_edge_position << std::endl;
	
	total_integral_scaling_factor = compton_edge_energy / compton_edge_position;
	
	is_calibrated = kTRUE;
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	DrawActive();
	
	return 0;
}



Int_t PSD_plot::CalculateFigureOfMerit(Double_t peak_cutoff, Double_t *fom) {
	
	if (figure_of_merit == NULL || figure_of_merit_needs_update == kTRUE) {
		CreateNewFigureOfMerit();
	}
	
	delete figure_of_merit_peak1;
	delete figure_of_merit_peak2;
	delete figure_of_merit_fit;
	
	figure_of_merit_peak1 = new TF1("peak1", "gaus", plot_y_min, peak_cutoff);
	figure_of_merit_peak2 = new TF1("peak2", "gaus", peak_cutoff, plot_y_max);
	figure_of_merit_fit = new TF1("figure_of_merit_fit", "gaus(0) + gaus(3)", plot_y_min, plot_y_max);
	figure_of_merit_fit->SetParNames("Constant1", "Mean1", "Sigma1", "Constant2", "Mean2", "Sigma2");
	
	Double_t par[6];
	figure_of_merit->Fit(figure_of_merit_peak1, "R");
	figure_of_merit->Fit(figure_of_merit_peak2, "R");
	figure_of_merit_peak1->GetParameters(&par[0]);
	figure_of_merit_peak2->GetParameters(&par[3]);
	figure_of_merit_fit->SetParameters(par);
	Int_t fit_result = figure_of_merit->Fit(figure_of_merit_fit, "R");
	
	figure_of_merit_fit->GetParameters(&par[0]);
	Double_t mean1 = par[1];
	Double_t sigma1 = par[2];
	Double_t mean2 = par[4];
	Double_t sigma2 = par[5];
	Double_t figure_of_merit_result = (mean2 - mean1) / (2.355 *(sigma1 + sigma2));
	
	std::cout << "Figure of merit is: " << figure_of_merit_result << std::endl;
	
	if (fom != NULL) {
		*fom = figure_of_merit_result;
	}
	
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
	
	return fit_result;
}

Int_t PSD_plot::CalculateFigureOfMerit(Double_t fit_start, Double_t fit_end, Double_t peak_cutoff, Double_t *fom) {
	
	if (figure_of_merit == NULL || figure_of_merit_needs_update == kTRUE) {
		CreateNewFigureOfMerit();
	}
	
	delete figure_of_merit_peak1;
	delete figure_of_merit_peak2;
	delete figure_of_merit_fit;
	
	figure_of_merit_peak1 = new TF1("peak1", "gaus", plot_y_min, peak_cutoff);
	figure_of_merit_peak2 = new TF1("peak2", "gaus", peak_cutoff, plot_y_max);
	figure_of_merit_fit = new TF1("figure_of_merit_fit", "gaus(0) + gaus(3)", fit_start, fit_end);
	figure_of_merit_fit->SetParNames("Constant1", "Mean1", "Sigma1", "Constant2", "Mean2", "Sigma2");
	
	Double_t par[6];
	figure_of_merit->Fit(figure_of_merit_peak1, "R");
	figure_of_merit->Fit(figure_of_merit_peak2, "R");
	figure_of_merit_peak1->GetParameters(&par[0]);
	figure_of_merit_peak2->GetParameters(&par[3]);
	figure_of_merit_fit->SetParameters(par);
	Int_t fit_result = figure_of_merit->Fit(figure_of_merit_fit, "R");
	
	figure_of_merit_fit->GetParameters(&par[0]);
	Double_t mean1 = par[1];
	Double_t sigma1 = par[2];
	Double_t mean2 = par[4];
	Double_t sigma2 = par[5];
	Double_t figure_of_merit_result = (mean2 - mean1) / (2.355 *(sigma1 + sigma2));
	
	std::cout << "Figure of merit is: " << figure_of_merit_result << std::endl;
	
	if (fom != NULL) {
		*fom = figure_of_merit_result;
	}
	
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
	
	return fit_result;
}

Int_t PSD_plot::CalculateFigureOfMerit(Double_t c1_g, Double_t mean1_g, Double_t sigma1_g, Double_t c2_g, Double_t mean2_g, Double_t sigma2_g, Double_t *fom) {
	
	if (figure_of_merit == NULL || figure_of_merit_needs_update == kTRUE) {
		CreateNewFigureOfMerit();
	}
	
	delete figure_of_merit_peak1;
	delete figure_of_merit_peak2;
	delete figure_of_merit_fit;
	
	figure_of_merit_fit = new TF1("figure_of_merit_fit", "gaus(0) + gaus(3)", plot_y_min, plot_y_max);
	figure_of_merit_fit->SetParNames("Constant1", "Mean1", "Sigma1", "Constant2", "Mean2", "Sigma2");
	
	Double_t par[6] = {c1_g, mean1_g, sigma1_g, c2_g, mean2_g, sigma2_g};
	figure_of_merit_fit->SetParameters(par);
	Int_t fit_result = figure_of_merit->Fit(figure_of_merit_fit, "R");
	
	figure_of_merit_fit->GetParameters(&par[0]);
	Double_t mean1 = par[1];
	Double_t sigma1 = par[2];
	Double_t mean2 = par[4];
	Double_t sigma2 = par[5];
	Double_t figure_of_merit_result = (mean2 - mean1) / (2.355 *(sigma1 + sigma2));
	
	std::cout << "Figure of merit is: " << figure_of_merit_result << std::endl;
	
	if (fom != NULL) {
		*fom = figure_of_merit_result;
	}
	
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
	
	return fit_result;
}

Int_t PSD_plot::CalculateFigureOfMerit(Double_t fit_start, Double_t fit_end, Double_t c1_g, Double_t mean1_g, Double_t sigma1_g, Double_t c2_g, Double_t mean2_g, Double_t sigma2_g, Double_t *fom) {
	
	if (figure_of_merit == NULL || figure_of_merit_needs_update == kTRUE) {
		CreateNewFigureOfMerit();
	}
	
	delete figure_of_merit_peak1;
	delete figure_of_merit_peak2;
	delete figure_of_merit_fit;
	
	figure_of_merit_fit = new TF1("figure_of_merit_fit", "gaus(0) + gaus(3)", fit_start, fit_end);
	figure_of_merit_fit->SetParNames("Constant1", "Mean1", "Sigma1", "Constant2", "Mean2", "Sigma2");
	
	Double_t par[6] = {c1_g, mean1_g, sigma1_g, c2_g, mean2_g, sigma2_g};
	figure_of_merit_fit->SetParameters(par);
	Int_t fit_result = figure_of_merit->Fit(figure_of_merit_fit, "R");
	
	figure_of_merit_fit->GetParameters(&par[0]);
	Double_t mean1 = par[1];
	Double_t sigma1 = par[2];
	Double_t mean2 = par[4];
	Double_t sigma2 = par[5];
	Double_t figure_of_merit_result = (mean2 - mean1) / (2.355 *(sigma1 + sigma2));
	
	std::cout << "Figure of merit is: " << figure_of_merit_result << std::endl;
	
	if (fom != NULL) {
		*fom = figure_of_merit_result;
	}
	
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
	
	return fit_result;
}

Int_t PSD_plot::GetFigureOfMeritFitParameters(Double_t *param_array) {
	
	if (figure_of_merit_fit == NULL) {
		return -1;
	} else {
		figure_of_merit_fit->GetParameters(param_array);
		return 0;
	}
}

void PSD_plot::ReloadFormats() {
	if (format_manager != NULL) {
		calibration_format = format_manager->HistFormat1D();
		plot_format = format_manager->HistFormat2D();
		figure_of_merit_format = format_manager->HistFormat1D();
	}
	plot_needs_update = kTRUE;
	calibration_needs_update = kTRUE;
	figure_of_merit_needs_update = kTRUE;
	DrawActive();
}