#include "utilities.hpp"

Int_t ScintUtils::PrintTH1D(TH1D *hist, std::ostream& stream) {
	
	if (hist == NULL) {
		return -1;
	}
	
	Int_t nbins = hist->GetNbinsX();
	
	for (int i = 1; i <= nbins; i++) {
		stream << hist->GetBinContent(i) << std::endl;
	}
	
	return 0;
}

Int_t ScintUtils::PrintTH1D(TH1D *hist, const char *filename) {
	
	if (hist == NULL || filename == NULL) {
		return -1;
	}
	
	std::fstream output;
	output.open(filename, std::fstream::in | std::fstream::out | std::fstream::app);
	
	Int_t nbins = hist->GetNbinsX();
	
	for (int i = 1; i <= nbins; i++) {
		output << hist->GetBinContent(i) << std::endl;
	}
	
	output.close();
	
	return 0;
}