#include "psdplot.hpp"

#include <fstream>
#include <iostream>


PSD_plot::PSD_plot(TPad *pad, const char *path, const char *name, size_t skiplines, FormatManager *fm) :
	data_name(name),
	calibration_name(name),
	calibration_title(";Total Integral; Counts"),
	plot_name(name),
	plot_title("; Total Integral; Q_{Tail} / Q_{Total}"),
	//plot_title("; Energy (keV-ee); Q_{Tail} / Q_{Total}"),
	pad(pad),
	data(NULL),
	calibration(NULL),
	plot(NULL),
	palette(NULL),
	plot_y_min(0.0),
	plot_y_max(1.0),
	file_read_format("i:j:height:total:slow:cc"),
	delim(','),
	plot_x_bins(100),
	plot_y_bins(100),
	is_calibrated(kFALSE),
	plot_is_drawn(kFALSE),
	total_integral_threshold(0.0),
	total_integral_scaling_factor(1.0) {
	
	data_name.append(".data");
	calibration_name.append(".calibration");
	plot_name.append(".plot");
	
	ReadDataFromFile(path, skiplines);
	
	x_min = data->GetMinimum("total");
	x_max = data->GetMaximum("total");
	
	
	if (fm != NULL) {
		calibration_format = fm->HistFormat1D();
		plot_format = fm->HistFormat2D();
	} else {
		calibration_format = FormatManager::DefaultHistFormat1D();
		plot_format = FormatManager::DefaultHistFormat2D();
	}
	
	active_plot = PSDPLOT_PLOT;
	CreateNewPlot();
}

PSD_plot::~PSD_plot() {
	delete data;
	delete calibration;
	delete plot;
}

void PSD_plot::DrawEnergyCalib() {
	calibration->Draw("AL");
}

void PSD_plot::DrawPlot() {
	plot_is_drawn = kTRUE;
	plot->Draw("COLZ");
}

void PSD_plot::SetXMin(Double_t value) {
	x_min = value;
	if (active_plot == PSDPLOT_PLOT && plot_is_drawn) {
		CreateNewPlot();
		DrawPlot();
	}
}

void PSD_plot::SetXMax(Double_t value) {
	x_max = value;
	if (active_plot == PSDPLOT_PLOT && plot_is_drawn) {
		CreateNewPlot();
		DrawPlot();
	}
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
	
	return 0;
}

Int_t PSD_plot::CreateNewPlot() {
	
	delete plot;
	//delete palette;
	plot = new TH2D(plot_name.c_str(), plot_title.c_str(), plot_x_bins, x_min, x_max, plot_y_bins, plot_y_min, plot_y_max);
	
	//data->Project(plot_name.c_str(), "cc:total");
	
	// Step through data and calculate each value to fill into the plot
	Long64_t datasize = data->GetEntries();
	Double_t total, cc;
	data->SetBranchAddress("total", &total);
	data->SetBranchAddress("cc", &cc);
	for (int i = 1; i <= datasize; i++) {
		data->GetEntry(i);
		if (total >= total_integral_threshold) {
			plot->Fill(total * total_integral_scaling_factor, cc);
		}
	}
	
	// Find the x & y NDC coordinates of the edge of the histogram
	Double_t ndc_x_max = (x_max - pad->GetX1()) / (pad->GetX2() - pad->GetX1());
	
	/***********************************************/
	/************* CONTINUE HERE!!!!!***************/
	/***********************************************/
	
	
	
	
	
	// Create the palette
	palette = new TPaletteAxis(x_max + plot_format.paletteMargin, plot_y_min, x_max + plot_format.paletteMargin + plot_format.paletteWidth, plot_y_max, plot);
	plot->GetListOfFunctions()->Add(palette, "palette");
	
	
	/*
	plot->Draw("COLZ");
	canvas->Update();
	
	
	palette = (TPaletteAxis *) plot->GetListOfFunctions()->FindObject("palette");
	if (palette == NULL) {
		std::cout << "palette is NULL!!!" << std::endl;
	} else {
		palette->SetY2NDC(plot_y_max / 2);
	}
	*/
	
	// Format the plot
	FormatPlot();
	

	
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

void PSD_plot::ScaleTotalIntegralData(Double_t value) {
	total_integral_scaling_factor = value;
	CreateNewPlot();
	if (active_plot == PSDPLOT_PLOT && plot_is_drawn) {
		DrawPlot();
	}
}