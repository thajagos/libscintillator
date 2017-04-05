#include "statistics.hpp"

#include "stdlib.h"


Double_t Statistics::MeanSquaredError(TH1D *hist, TF1 *fit) {
	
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


Double_t Statistics::MeanAbsolutePercentageError(TH1D *hist, TF1 *fit) {
	
	Int_t hist_size = hist->GetSize();
	
	Double_t fit_min, fit_max;
	fit->GetRange(fit_min, fit_max);
	
	Double_t sum_errors = 0;
	Int_t num = 0;
	
	for (Int_t i = 1; i < hist_size; i++) {
		
		Double_t bin_center = hist->GetBinCenter(i);
		
		if (bin_center >= fit_min && bin_center <= fit_max) {
			
			Double_t bin_value = hist->GetBinContent(i);
			Double_t fit_value = fit->Eval(bin_center);
			
			sum_errors += fabs((bin_value - fit_value) / bin_value);
			num++;
		}
	}
	
	return 100 * sum_errors / num;
}

Double_t Statistics::SymmetricMeanAbsolutePercentageError(TH1D *hist, TF1 *fit) {
	
	Int_t hist_size = hist->GetSize();
	
	Double_t fit_min, fit_max;
	fit->GetRange(fit_min, fit_max);
	
	Double_t sum_errors = 0;
	Int_t num = 0;
	
	for (Int_t i = 1; i < hist_size; i++) {
		
		Double_t bin_center = hist->GetBinCenter(i);
		
		if (bin_center >= fit_min && bin_center <= fit_max) {
			
			Double_t bin_value = hist->GetBinContent(i);
			Double_t fit_value = fit->Eval(bin_center);
			
			sum_errors += fabs(fit_value - bin_value) / ((fabs(bin_value) + fabs(fit_value)) / 2);
			num++;
		}
	}
	
	return 100 * sum_errors / num;
}