#include "utilities.hpp"

Int_t ScintUtils::PrintTH1D(TH1D *hist, std::ostream& stream, const char *delim) {
	
	if (hist == NULL) {
		return -1;
	}
	
	Int_t nbins = hist->GetNbinsX();
	
	for (int i = 1; i <= nbins; i++) {
		stream << hist->GetBinCenter(i) << delim << hist->GetBinContent(i) << std::endl;
	}
	
	return 0;
}

Int_t ScintUtils::PrintTH1D(TH1D *hist, const char *filename, const char *delim) {
	
	if (hist == NULL || filename == NULL) {
		return -1;
	}
	
	std::fstream output;
	output.open(filename, std::fstream::in | std::fstream::out | std::fstream::trunc);
	
	Int_t nbins = hist->GetNbinsX();
	
	for (int i = 1; i <= nbins; i++) {
		output << hist->GetBinCenter(i) << delim << hist->GetBinContent(i) << std::endl;
	}
	
	output.close();
	
	return 0;
}