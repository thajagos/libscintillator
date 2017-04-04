#include "lifetime.hpp"

#include <sstream>
#include <string>


LifetimePlot::LifetimePlot() {
	
}

void LifetimePlot::CalculateBinNum(struct LTRange *range) {
	range->bin_num = (range->end - range->start) / range->timebase;
}

struct LTRange LifetimePlot::CreateRange(Int_t start, Int_t end, Double_t timebase) {
	
	struct LTRange range;
	range.start = start;
	range.end = end;
	range.timebase = timebase;
	CalculateBinNum(&range);
	
	return range;
}

TNtupleD *LifetimePlot::CreateTNtupleDForLifetime(const char *name, const char *path) {
	TNtupleD *data = new TNtupleD(name, name, "timediff");
	data->ReadFile(path);
	return data;
}

TH1D *LifetimePlot::CreateTH1DForData(TNtupleD *data, const char *col_name, LTRange range, TIME_UNIT tunit, TH1D *old_hist) {
	
	std::string name;
	
	if (old_hist == NULL) {
		name = std::string(data->GetName());
		name.append("_h1d");
	} else {
		name = std::string(old_hist->GetName());
		delete old_hist;
	}
	
	std::stringstream title;
	
	std::string unit_s;
	if (tunit == UNIT_micros) {
		unit_s = std::string("#mus");
	} else {
		unit_s = UNITS::GetTimeUnitString(tunit);
	}
	
	title << "; Time (" << unit_s << "); Counts";
	
	TH1D *hist = new TH1D(name.c_str(), title.str().c_str(), range.bin_num, range.start, range.end);
	
	data->Project(name.c_str(), col_name);
	
	return hist;
}

TH1D *LifetimePlot::CreateNormalizedTH1DForData(TNtupleD *data, const char *col_name, LTRange range, TIME_UNIT tunit, Double_t maxvalue, TH1D *old_hist) {
	
	std::string name;
	
	if (old_hist == NULL) {
		name = std::string(data->GetName());
		name.append("_normalizedh1d");
	} else {
		name = std::string(old_hist->GetName());
		delete old_hist;
	}
	
	std::stringstream title;
	
	std::string unit_s;
	if (tunit == UNIT_micros) {
		unit_s = std::string("#mus");
	} else {
		unit_s = UNITS::GetTimeUnitString(tunit);
	}
	
	title << "; Time (" << unit_s << "); Normalized Counts";
	
	TH1D *hist = new TH1D(name.c_str(), title.str().c_str(), range.bin_num, range.start, range.end);
	
	data->Project(name.c_str(), col_name);
	
	hist->Scale(maxvalue / hist->GetMaximum());
	
	return hist;
}

TH1D *LifetimePlot::CreateTH1DForLifetime(const char *name, const char *path, LTRange range, TIME_UNIT tunit, TNtupleD **data_p) {
	
	TNtupleD *data = CreateTNtupleDForLifetime(name, path);
	
	TH1D *hist = CreateTH1DForData(data, "timediff", range, tunit);
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return hist;
}

TH1D *LifetimePlot::CreateNormalizedTH1DForLifetime(const char *name, const char *path, LTRange range, TIME_UNIT tunit, Double_t maxvalue, TNtupleD **data_p) {
	
	TNtupleD *data = CreateTNtupleDForLifetime(name, path);
	
	TH1D *hist = CreateNormalizedTH1DForData(data, "timediff", range, tunit, maxvalue);
	
	if (data_p != NULL) {
		*data_p = data;
	} else {
		delete data;
	}
	
	return hist;
}

TF1 *LifetimePlot::FitTH1DExponential(TH1D *hist, Double_t start, Double_t end, Double_t I0_guess, Double_t lifetime_guess, const char *name, TFitResultPtr *fit_result, const char *options) {
	
	std::string fit_name;
	if (name == NULL) {
		fit_name = std::string(hist->GetName());
		fit_name.append("_expfit");
	} else {
		fit_name = std::string(name);
	}
	
	TF1 *fit = new TF1(fit_name.c_str(), "[0]*exp(-x/[1])", start, end);
	fit->SetParNames("I0", "Lifetime");
	fit->SetParameters(I0_guess, lifetime_guess);
	
	std::string fit_options = std::string(options);
	fit_options.append("RS");
	
	TFitResultPtr result = hist->Fit(fit, fit_options.c_str());
	if (fit_result) {
		*fit_result = result;
	}
	
	return fit;
}


Double_t LifetimePlot::CalculateMeanSquaredError(TH1D *hist, TF1 *fit) {
	
	Int_t hist_size = hist->GetSize();
	
	Double_t fit_min, fit_max;
	fit->GetRange(fit_min, fit_max);
	
	Double_t sum_squared_error = 0;
	Int_t num = 0;
	
	for (Int_t i = 1; i < hist_size; i++) {
		
		Double_t bin_center = hist->GetBinCenter(i);
		
		if (bin_center >= fit_min && bin_center <= fit_max) {
			
			Double_t bin_value = hist->GetBinContent(i);
			Double_t fit_value = fit->Eval(bin_center);
			
			sum_squared_error += pow(fit_value - bin_value, 2);
			num++;
		}
	}
	
	return sum_squared_error / num;
}
